#include "Header.hpp"

namespace bloq
{
	std::unique_ptr<Statement> Statement::Parse(const Interpreter& interpreter, int& i)
	{
		switch (interpreter.GetToken(i).type)
		{
		case TokenType::If:
			return std::move(std::make_unique<IfStatement>(interpreter, i));
		case TokenType::Print:
			return std::move(std::make_unique<PrintStatement>(interpreter, i));
		}

		return std::move(std::make_unique<ExpressionStatement>(interpreter, i));
	}

	std::ostream& operator<<(std::ostream& out, const Statement& statement)
	{
		statement.ToCode(out);
		return out;
	}

	RootStatement::RootStatement(const Interpreter& interpreter, int& i)
	{
		while (interpreter.GetToken(i).type != TokenType::Eof)
		{
			auto statement = Statement::Parse(interpreter, i);

			if (statement)
				statements.push_back(std::move(statement));

			++i;
		}
	}

	void RootStatement::Evaluate() const
	{
		for (auto& statement : statements)
		{
			statement->Evaluate();
		}
	}

	void RootStatement::ToCode(std::ostream& out) const
	{
		for (auto& statement : statements)
		{
			out << *statement << std::endl;
		}
	}

	BlockStatement::BlockStatement(const Interpreter& interpreter, int& i, const std::initializer_list<TokenType>& endTokenTypes)
	{
		++i;
		auto& t = endTokenTypes;

		// find==end‚ÅendTokenTypes‚Ì’†‚ÉcurrentToken‚ª‚ ‚é‚©’²‚×‚Ä‚é
		while (std::find(t.begin(), t.end(), interpreter.GetToken(i).type) == t.end() && interpreter.GetToken(i).type != TokenType::Eof)
		{
			auto statement = Statement::Parse(interpreter, i);

			if (statement)
				statements.push_back(std::move(statement));

			++i;
		}
	}

	void BlockStatement::Evaluate() const
	{
		for (auto& statement : statements)
		{
			statement->Evaluate();
		}
	}

	void BlockStatement::ToCode(std::ostream& out) const
	{
		for (auto& statement : statements)
		{
			out << *statement << std::endl;
		}
	}

	IfStatement::IfStatement(const Interpreter& interpreter, int& i)
	{
		++i;
		auto condition = Expression::Parse(Priority::Lowest, interpreter, i);
		++i;
		// make_unique‚Åinitializer_list‚ªŽg‚¦‚Ë‚¦‚©‚ç‚±‚¤‚È‚Á‚½(‚«‚Á‚½‚Ë‚¦)
		auto then = std::unique_ptr<BlockStatement>(new BlockStatement(interpreter, i, { TokenType::End }));
		++i;

		pairs.emplace_back(condition, then);
	}

	void IfStatement::Evaluate() const
	{
		auto temp = pairs[0].condition->Evaluate();
		BoolValue* value = dynamic_cast<BoolValue*>(temp.get());

		if (value == nullptr)
		{
			IllegalExpressionTypeError();
			return;
		}

		if (value->value)
		{
			pairs[0].then->Evaluate();
		}
		else
		{
			std::cout << "else" << std::endl;
		}
	}

	void IfStatement::ToCode(std::ostream& out) const
	{
		out << "if " << *pairs[0].condition << std::endl << *pairs[0].then << "end";
	}

	PrintStatement::PrintStatement(const Interpreter& interpreter, int& i)
	{
		++i;
		expression = Expression::Parse(Priority::Lowest, interpreter, i);
		++i;
	}

	void PrintStatement::Evaluate() const
	{
		std::cout << *expression->Evaluate() << std::endl;
	}

	void PrintStatement::ToCode(std::ostream& out) const
	{
		out << "print " << *expression;
	}

	ExpressionStatement::ExpressionStatement(const Interpreter& interpreter, int& i)
	{
		expression = Expression::Parse(Priority::Lowest, interpreter, i);
		++i;
	}

	void ExpressionStatement::Evaluate() const
	{
		auto _ = expression->Evaluate();
	}

	void ExpressionStatement::ToCode(std::ostream& out) const
	{
		out << *expression;
	}
}
