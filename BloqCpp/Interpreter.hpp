#pragma once

namespace bloq
{
	enum class Priority;
	class Expression;
	class Statement;
	class RootStatement;

	class Interpreter
	{
	private:
		struct TokenPattern
		{
			TokenType tokenType;
			std::string pattern;

			TokenPattern(const TokenType& tokenType, const std::string& pattern) : tokenType(tokenType), pattern(pattern)
			{
			}
		};

		std::vector<TokenPattern> tokenPatterns;
		std::vector<Token> tokens;
		std::unique_ptr<RootStatement> root = nullptr;

	public:
		Interpreter();
		void Tokenize(std::string code);
		Token GetToken(const int& i) const;
		void Parse();
		void Evaluate();

	private:
		Token ToToken(const std::string& literal);
	};
}
