#pragma once

namespace bloq
{
	class Statement
	{
	public:
		static std::unique_ptr<Statement> Parse(const Interpreter& interpreter, int& i);
        virtual ~Statement() = default;
		virtual void Evaluate() const = 0;
		virtual void ToCode(std::ostream& out) const = 0;
	};

	std::ostream& operator<<(std::ostream& out, const Statement& statement);

	class RootStatement : public Statement
	{
	public:
		std::vector<std::unique_ptr<Statement>> statements;

		RootStatement(const Interpreter& interpreter, int& i);
		virtual void Evaluate() const override;
		virtual void ToCode(std::ostream& out) const override;
	};

	class BlockStatement : public Statement
	{
	public:
		std::vector<std::unique_ptr<Statement>> statements;

		BlockStatement(const Interpreter& interpreter, int& i, const std::initializer_list<TokenType>& endTokenTypes);
		virtual void Evaluate() const override;
		virtual void ToCode(std::ostream& out) const override;
	};

	class IfStatement : public Statement
	{
	public:
		struct Pair
		{
			std::unique_ptr<Expression> condition = nullptr;
			std::unique_ptr<BlockStatement> then = nullptr;

			Pair(std::unique_ptr<Expression>& condition, std::unique_ptr<BlockStatement>& then)
			{
				this->condition = std::move(condition);
				this->then = std::move(then);
			}
		};

		std::vector<Pair> pairs;

		IfStatement(const Interpreter& interpreter, int& i);
		virtual void Evaluate() const override;
		virtual void ToCode(std::ostream& out) const override;
	};

	class PrintStatement : public Statement
	{
	public:
		std::unique_ptr<Expression> expression = nullptr;

		PrintStatement(const Interpreter& interpreter, int& i);
		virtual void Evaluate() const override;
		virtual void ToCode(std::ostream& out) const override;
	};

	class ExpressionStatement : public Statement
	{
	public:
		std::unique_ptr<Expression> expression = nullptr;

		ExpressionStatement(const Interpreter& interpreter, int& i);
		virtual void Evaluate() const override;
		virtual void ToCode(std::ostream& out) const override;
	};
}
