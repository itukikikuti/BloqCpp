#pragma once

namespace bloq
{
	struct Value
	{
        virtual ~Value() = default;
		virtual void ToCode(std::ostream& out) const = 0;
	};

	std::ostream& operator<<(std::ostream& out, const Value& value);

	struct IntValue : public Value
	{
		int value;

		IntValue(const int& value = 0);
		virtual void ToCode(std::ostream& out) const override;
	};

	struct BoolValue : public Value
	{
		bool value;

		BoolValue(const bool& value = 0);
		virtual void ToCode(std::ostream& out) const override;
	};

	struct StringValue : public Value
	{
		std::string value;

		StringValue(const std::string& value = "");
		virtual void ToCode(std::ostream& out) const override;
	};
}
