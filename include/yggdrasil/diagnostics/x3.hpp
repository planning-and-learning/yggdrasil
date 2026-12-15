// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef YGG_DIAGNOSTICS_X3_HPP_
#define YGG_DIAGNOSTICS_X3_HPP_

#include "yggdrasil/diagnostics/declarations.hpp"
#include "yggdrasil/diagnostics/diagnostic.hpp"
#include "yggdrasil/diagnostics/errors.hpp"

#include <boost/spirit/home/x3.hpp>
#include <boost/spirit/home/x3/support/utility/error_reporting.hpp>
#include <concepts>
#include <functional>
#include <iterator>
#include <optional>
#include <string>
#include <string_view>
#include <urd/repr/sequences/sequence.hpp>
#include <urd/store.hpp>

namespace ygg::diagnostics
{

/// Input iterators and stream are borrowed during parsing; make_diagnostic() returns an owned snapshot.
/// The input must remain unchanged and all positions/AST tags must belong to this handler.
template<typename It>
class ErrorHandler : public boost::spirit::x3::error_handler<It>
{
    static_assert(std::forward_iterator<It> && std::same_as<std::iter_value_t<It>, char>, "ErrorHandler requires forward byte-character iterators");

public:
    struct RecordedError
    {
        It position;
        std::string message;
        urd::Store<urd::sequence<DiagnosticNote>> notes = {};
    };

    ErrorHandler(It first, It last, std::ostream& output, std::string file = "", int tabs = 4) :
        boost::spirit::x3::error_handler<It>(first, last, output, file, tabs),
        m_output(&output),
        m_file(std::move(file)),
        m_tabs(tabs)
    {
        if (tabs < 1)
            throw std::invalid_argument("tab_width must be at least 1");
    }

    const std::string& file() const noexcept { return m_file; }

    int tabs() const noexcept { return m_tabs; }

    void clear_error() noexcept { m_error.reset(); }

    const std::optional<RecordedError>& last_error() const noexcept { return m_error; }

    void record_error(It position, std::string message, urd::Store<urd::sequence<DiagnosticNote>> notes = {})
    {
        if (!m_error)
            m_error = RecordedError { position, std::move(message), std::move(notes) };
    }

    Diagnostic diagnostic(std::string fallback, It position) const
    {
        if (m_error)
            return Diagnostic { m_error->message, source_span(m_error->position, m_error->position), m_error->notes };
        return make_diagnostic(position, std::move(fallback));
    }

    void report_error() const
    {
        if (m_error)
            *m_output << format_diagnostic(diagnostic(m_error->message, m_error->position));
    }

    SourceSpan source_span(It first, It last) const
    {
        const auto& cache = this->get_position_cache();
        if (!m_source)
            m_source = std::make_shared<const Source>(std::string(cache.first(), cache.last()), m_file, m_tabs);
        return SourceSpan(m_source, std::distance(cache.first(), first), std::distance(cache.first(), last));
    }

    Diagnostic make_diagnostic(It first, It last, std::string message) const { return Diagnostic { std::move(message), source_span(first, last) }; }

    Diagnostic make_diagnostic(It position, std::string message) const { return make_diagnostic(position, position, std::move(message)); }

    Diagnostic make_diagnostic(const boost::spirit::x3::position_tagged& node, std::string message) const
    {
        if (node.id_first < 0 || node.id_last < 0)
            return Diagnostic { std::move(message) };
        const auto range = this->position_of(node);
        return make_diagnostic(range.begin(), range.end(), std::move(message));
    }

    void operator()(It position, const std::string& message) const { *m_output << format_diagnostic(make_diagnostic(position, message)); }

    void operator()(It first, It last, const std::string& message) const { *m_output << format_diagnostic(make_diagnostic(first, last, message)); }

    void operator()(const boost::spirit::x3::position_tagged& node, const std::string& message) const
    { *m_output << format_diagnostic(make_diagnostic(node, message)); }

private:
    std::ostream* m_output;
    std::string m_file;
    int m_tabs;
    std::optional<RecordedError> m_error;
    mutable std::shared_ptr<const Source> m_source;
};

template<typename It>
std::string format_error_at(const ErrorHandler<It>& source, It position, const std::string& message)
{ return format_diagnostic(source.make_diagnostic(position, message)); }

template<typename It>
std::string format_error_at(const ErrorHandler<It>& source, const boost::spirit::x3::position_tagged& node, const std::string& message)
{
    if (node.id_first < 0 || node.id_last < 0)
        return message;
    return format_error_at(source, source.position_of(node).begin(), message);
}

struct ErrorHandlerBase
{
    template<typename It, typename Ast, typename Context>
    void on_success(const It& first, const It& last, Ast& ast, const Context& context)
    { boost::spirit::x3::get<boost::spirit::x3::error_handler_tag>(context).get().tag(ast, first, last); }

    template<typename It, typename Exception, typename Context>
    boost::spirit::x3::error_handler_result on_error(It&, const It& last, const Exception& error, const Context& context)
    {
        auto message = "Error! Expecting: " + std::string(error.which()) + " here:";
        auto& handler = boost::spirit::x3::get<boost::spirit::x3::error_handler_tag>(context).get();
        auto position = error.where();
        boost::spirit::x3::skip_over(position, last, context);
        handler.record_error(position, message);
        handler.report_error();
        return boost::spirit::x3::error_handler_result::fail;
    }
};

/// Label a grammar expression without changing its grammar or scanning its input separately.
struct ContextDirective
{
    /// A string literal, so grammars can define their rules constexpr: built at compile time,
    /// with nothing left to run (or throw) during static initialization.
    std::string_view name;

    template<typename Subject>
    constexpr auto operator[](const Subject& subject) const
    { return boost::spirit::x3::as_parser(subject).on_error(*this); }

    template<typename It, typename Exception, typename Context>
    boost::spirit::x3::error_handler_result operator()(It& first, const It& last, const Exception& error, const Context& parser_context) const
    {
        auto start = first;
        boost::spirit::x3::skip_over(start, last, parser_context);
        auto position = error.where();
        boost::spirit::x3::skip_over(position, last, parser_context);
        auto& handler = boost::spirit::x3::get<boost::spirit::x3::error_handler_tag>(parser_context).get();
        handler.record_error(position,
                             "Expected " + std::string(error.which()) + " while parsing " + std::string(name),
                             { DiagnosticNote { std::string(name) + " starts here", handler.source_span(start, start) } });
        return boost::spirit::x3::error_handler_result::rethrow;
    }
};

constexpr auto context(std::string_view name) { return ContextDirective { name }; }

/// Whitespace and ';' line comments, the layout shared by PDDL and the DL and policy syntaxes.
inline auto comment_skipper()
{ return boost::spirit::x3::ascii::space | (';' >> *(boost::spirit::x3::char_ - boost::spirit::x3::eol) >> (boost::spirit::x3::eol | boost::spirit::x3::eoi)); }

/// A character of a symbol: anything but parentheses, ';' and whitespace, which end one in that layout.
inline constexpr auto symbol_character = boost::spirit::x3::char_ - '(' - ')' - ';' - boost::spirit::x3::ascii::space;

/// The keyword `text` in any case, as a whole symbol: not followed by another symbol character.
constexpr auto keyword(const char* text)
{
    return boost::spirit::x3::rule<class KeywordClass> { text } =
               boost::spirit::x3::lexeme[boost::spirit::x3::no_case[boost::spirit::x3::lit(text)] >> !symbol_character];
}

/// The x3 context of rules parsed with comment_skipper() that report errors through Handler.
template<typename Handler>
using ParserContext = boost::spirit::x3::
    context<boost::spirit::x3::error_handler_tag, std::reference_wrapper<Handler>, boost::spirit::x3::phrase_parse_context<decltype(comment_skipper())>::type>;

/// The x3 context of rules parsed from a std::string.
using StringParserContext = ParserContext<StringErrorHandler>;

/// The error handler of the input being read, if any, so that semantic checks after parsing report their errors at
/// the AST node's position in the source.
struct DiagnosticContext
{
    std::optional<std::reference_wrapper<const StringErrorHandler>> active;

    /// Makes an error handler the active one until the scope ends.
    struct Scope
    {
        Scope(DiagnosticContext& diagnostics_, const StringErrorHandler& error_handler) : diagnostics(diagnostics_), previous(diagnostics_.active)
        { diagnostics_.active = std::cref(error_handler); }

        ~Scope() { diagnostics.active = previous; }

        Scope(const Scope&) = delete;
        Scope& operator=(const Scope&) = delete;
        Scope(Scope&&) = delete;
        Scope& operator=(Scope&&) = delete;

        DiagnosticContext& diagnostics;
        std::optional<std::reference_wrapper<const StringErrorHandler>> previous;
    };

    static ParseError parse_error(const StringErrorHandler& error_handler, const std::string& fallback, StringIterator position)
    {
        auto error = ParseError(fallback);
        error.set_diagnostic(error_handler.diagnostic(fallback, position));
        return error;
    }

    /// The input from the start of `first` to the end of `last`; empty without an active error handler.
    [[nodiscard]] std::string source(const boost::spirit::x3::position_tagged& first, const boost::spirit::x3::position_tagged& last) const
    {
        if (!active)
            return {};
        return std::string(active->get().position_of(first).begin(), active->get().position_of(last).end());
    }

    template<std::derived_from<SemanticError> Error>
    [[noreturn]] void throw_at(const boost::spirit::x3::position_tagged& node, Error error) const
    {
        if (active)
            error.set_diagnostic(active->get().make_diagnostic(node, error.message()));
        throw error;
    }

    template<std::derived_from<SemanticError> Error>
    [[noreturn]] void throw_at(StringIterator position, Error error) const
    {
        if (active)
            error.set_diagnostic(active->get().make_diagnostic(position, error.message()));
        throw error;
    }
};

/// Parses all of [first, last) with comment_skipper(); a recorded error or trailing input fails the parse.
template<typename It, typename Parser, typename Ast>
bool parse_full(It& first, It last, const Parser& parser, Ast& ast, ErrorHandler<It>& error_handler)
{
    error_handler.clear_error();
    ast = Ast {};
    const auto grammar = boost::spirit::x3::with<boost::spirit::x3::error_handler_tag>(std::ref(error_handler))[parser];
    if (!boost::spirit::x3::phrase_parse(first, last, grammar, comment_skipper(), ast) || error_handler.last_error())
        return false;
    if (first != last)
        error_handler.record_error(first, "Unexpected trailing input.");
    return first == last;
}

template<typename Parser, typename Ast>
bool parse_full(const std::string& source, const Parser& parser, Ast& ast, StringErrorHandler& error_handler)
{
    auto first = source.begin();
    return parse_full(first, source.end(), parser, ast, error_handler);
}

}  // namespace ygg::diagnostics

namespace boost::spirit::x3
{

template<typename Subject>
struct get_info<guard<Subject, ygg::diagnostics::ContextDirective>>
{
    using result_type = std::string;

    std::string operator()(const guard<Subject, ygg::diagnostics::ContextDirective>& parser) const { return std::string(parser.handler.name); }
};

}  // namespace boost::spirit::x3

#endif
