#include "parser.h"
#include <stdexcept>

static bool is_keyword(const token& t, const std::string& value) {
    return t.type == token_type::KEYWORD && t.value == value;
}

AstNode Parser::parse_program() {
    AstNode program{ "program", "" };

    while (is_keyword(current, "Load") || is_keyword(current, "Laod")) {
        advance();
        token first = expect(token_type::IDENTIFIER);
        std::string module = first.value;
        if (current.type == token_type::DOT) {
            advance();
            token second = expect(token_type::IDENTIFIER);
            module += "." + second.value;
        }
        if (current.type == token_type::SEMICOLON) advance();
        program.children.push_back(AstNode{ "load", module });
    }

    expect(token_type::KEYWORD, "program");
    token name = expect(token_type::IDENTIFIER);
    program.children.push_back(AstNode{ "name", name.value });
    if (current.type == token_type::SEMICOLON) advance();
    expect(token_type::KEYWORD, "begin");

    while (true) {
        if (current.type == token_type::EOF_TOKEN) {
            throw std::runtime_error("Unexpected end of file: expected 'end'");
        }
        if (is_keyword(current, "end")) {
            advance();
            if (current.type == token_type::SEMICOLON) advance();
            break;
        }
        if (is_keyword(current, "program")) {
            advance();
            if (current.type == token_type::IDENTIFIER) advance();
            expect(token_type::KEYWORD, "end");
            if (current.type == token_type::SEMICOLON) advance();
            break;
        }
        program.children.push_back(parse_statement());
    }
    return program;
}

AstNode Parser::parse_statement() {
    if (is_keyword(current, "int") || is_keyword(current, "double") ||
        is_keyword(current, "char") || is_keyword(current, "string")) {
        token type = advance();
        token name = expect(token_type::IDENTIFIER);

        AstNode decl{ "var_decl", name.value };
        decl.children.push_back(AstNode{ "type", type.value });
        if (current.type == token_type::OPERATOR && current.value == "=") {
            advance();
            decl.children.push_back(parse_expr());
        }
        if (current.type == token_type::SEMICOLON) advance();
        return decl;
    }

    if (is_keyword(current, "print")) {
        advance();
        AstNode print{ "print", "" };
        if (current.type == token_type::SEMICOLON) {
            advance();
        } else {
            print.children.push_back(parse_expr());
            if (current.type == token_type::SEMICOLON) advance();
        }
        return print;
    }

    if (current.type == token_type::IDENTIFIER) {
        token name = advance();
        expect(token_type::OPERATOR, "=");
        AstNode assign{ "assign", name.value };
        assign.children.push_back(parse_expr());
        if (current.type == token_type::SEMICOLON) advance();
        return assign;
    }

    throw std::runtime_error("Unknown statement at " + std::to_string(current.line) + ":" +
                             std::to_string(current.column));
}

AstNode Parser::parse_expr() {
    AstNode left = parse_primary();
    while (current.type == token_type::OPERATOR &&
           (current.value == "+" || current.value == "-" ||
            current.value == "*" || current.value == "/" ||
            current.value == "%")) {
        token op = advance();
        AstNode right = parse_primary();
        AstNode binary{ "binary", op.value };
        binary.children.push_back(std::move(left));
        binary.children.push_back(std::move(right));
        left = std::move(binary);
    }
    return left;
}

AstNode Parser::parse_primary() {
    if (current.type == token_type::NUMBER) {
        token t = advance();
        return AstNode{ "number", t.value };
    }
    if (current.type == token_type::STRING) {
        token t = advance();
        std::string inner = t.value;
        if (inner.size() >= 2 && inner.front() == '"' && inner.back() == '"') {
            inner = inner.substr(1, inner.size() - 2);
        }
        return AstNode{ "string", inner };
    }
    if (current.type == token_type::IDENTIFIER) {
        token t = advance();
        return AstNode{ "id", t.value };
    }
    if (current.type == token_type::OPERATOR && current.value == "(") {
        advance();
        AstNode inner = parse_expr();
        expect(token_type::OPERATOR, ")");
        return inner;
    }
    throw std::runtime_error("Unknown expression at " + std::to_string(current.line) + ":" +
                             std::to_string(current.column));
}
