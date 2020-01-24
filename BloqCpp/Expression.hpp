#pragma once

namespace bloq
{
	enum class Priority
	{
		Prefix = 4,
		MulDivMod = 3,
		LessGreater = 2,
		Equals = 1,
		Lowest = 0,
	};

	class Expression
	{
	protected:
		static Priority GetInfixPriority(const Token& token);
	public:
		static std::unique_ptr<Expression> Parse(const Priority& priority, const Interpreter& interpreter, int& i);
        virtual ~Expression() = default;
		virtual std::unique_ptr<Value> Evaluate() const = 0;
		virtual void ToCode(std::ostream& out) const = 0;
	};

	std::ostream& operator<<(std::ostream& out, const Expression& expression);

	class PrefixExpression : public Expression
	{
	public:
		std::unique_ptr<Expression> right = nullptr;
	};

	class InfixExpression : public Expression
	{
	public:
		std::unique_ptr<Expression> left = nullptr;
		std::unique_ptr<Expression> right = nullptr;

		static std::unique_ptr<InfixExpression> Parse(std::unique_ptr<Expression>& left, const Interpreter& interpreter, int& i);
	};

	class IncrementExpression : public PrefixExpression
	{
	public:
		IncrementExpression(const Interpreter& interpreter, int& i);
		virtual std::unique_ptr<Value> Evaluate() const override;
		virtual void ToCode(std::ostream& out) const override;
	};

	class IntLiteralExpression : public Expression
	{
	public:
		int value;

		IntLiteralExpression(const Interpreter& interpreter, int& i);
		virtual std::unique_ptr<Value> Evaluate() const override;
		virtual void ToCode(std::ostream& out) const override;
	};

	class StringLiteralExpression : public Expression
	{
	public:
		std::string value;

		StringLiteralExpression(const Interpreter& interpreter, int& i);
		virtual std::unique_ptr<Value> Evaluate() const override;
		virtual void ToCode(std::ostream& out) const override;
	};

	class IdentifierExpression : public Expression
	{
	public:
		std::string identifier;

		IdentifierExpression(const Interpreter& interpreter, int& i);
		virtual std::unique_ptr<Value> Evaluate() const override;
		virtual void ToCode(std::ostream& out) const override;
	};

	class ModExpression : public InfixExpression
	{
	public:
		ModExpression(const Interpreter& interpreter, int& i);
		virtual std::unique_ptr<Value> Evaluate() const override;
		virtual void ToCode(std::ostream& out) const override;
	};

	class EqualExpression : public InfixExpression
	{
	public:
		EqualExpression(const Interpreter& interpreter, int& i);
		virtual std::unique_ptr<Value> Evaluate() const override;
		virtual void ToCode(std::ostream& out) const override;
	};

	class LessExpression : public InfixExpression
	{
	public:
		LessExpression(const Interpreter& interpreter, int& i);
		virtual std::unique_ptr<Value> Evaluate() const override;
		virtual void ToCode(std::ostream& out) const override;
	};
}
