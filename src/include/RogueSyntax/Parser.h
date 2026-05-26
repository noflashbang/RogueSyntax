#pragma once

#include "StandardLib.h"
#include "Token.h"
#include "Lexer.h"
#include "AstNode.h"
#include "AstNodeStore.h"

typedef std::function<IExpression*()> PrefixParseFn;
typedef std::function<IExpression*(IExpression*)> InfixParseFn;

enum class Precedence
{
	LOWEST,
	EQUALS,      // ==
	LESSGREATER, // > or <
	SUM,         // +
	PRODUCT,     // *
	PREFIX,      // -X or !X
	CALL,        // myFunction(X)
	INDEX,       // array[index]
	ASSIGN,      // =
};

const std::map<TokenType, Precedence>& GetPrecedences();


class Parser
{
public:
	Parser(const Lexer& lexer);
	~Parser() = default;
	std::shared_ptr<Program> ParseProgram(const std::string& sourceName);
	std::vector<std::string> Errors() const;
protected:

	void NextToken();
	IStatement* ParseStatement();

	IExpression* ParseExpression(const Precedence precedence);

	IExpression* ParseIdentifier();
	IExpression* ParseNullLiteral();
	IExpression* ParseIntegerLiteral();
	IExpression* ParseDecimalLiteral();
	IExpression* ParseStringLiteral();
	IExpression* ParseArrayLiteral();
	IExpression* ParseHashLiteral();

	IExpression* ParsePrefixExpression();
	IExpression* ParseInfixExpression(const IExpression* left);
	IExpression* ParseBoolean();
	IExpression* ParseGroupedExpression();
	IExpression* ParseFunctionLiteral();
	IExpression* ParseCallExpression(const IExpression* function);
	IExpression* ParseIndexExpression(const IExpression* left);
	IExpression* ParseAssignExpression(const IExpression* left);
	IExpression* ParseOpAssignExpression(const IExpression* left);

	IStatement* ParseIfStatement();
	IStatement* ParseWhileStatement();
	IStatement* ParseForStatement();

	IStatement* ParseBlockStatement();
	IStatement* ParseLetStatement();
	IStatement* ParseReturnStatement();
	IStatement* ParseBreakStatement();
	IStatement* ParseContinueStatement();
	IStatement* ParseExpressionStatement();

	bool ExpectPeek(const TokenType& expectedType);
	bool CurrentTokenIs(const TokenType& type) const;
	bool PeekTokenIs(const TokenType& type) const;

	
	void AddError(const std::string& error);

	void PeekError(const TokenType& type);

private:

	void RegisterPrefix(const TokenType& type, const PrefixParseFn& fn);
	void RegisterInfix(const TokenType& type, const InfixParseFn& fn);

	Precedence PeekPrecedence() const;
	Precedence CurrentPrecedence() const;

	Lexer _lexer;
	RSToken _currentToken;
	RSToken _nextToken;

	std::vector<std::string> _errors;
	std::map<TokenType, PrefixParseFn> _prefixDispatch;
	std::map<TokenType, InfixParseFn> _infixDispatch;

	std::shared_ptr<AstNodeStore> _currentStore;
};