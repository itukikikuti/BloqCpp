#pragma once

namespace bloq
{
	struct IllegalTokenError
	{
		IllegalTokenError()
		{
			std::cout << "\033[31m" << "IllegalTokenError" << "\033[m" << std::endl;
			std::abort();
		}
	};

	struct IllegalExpressionTypeError
	{
		IllegalExpressionTypeError()
		{
			std::cout << "\033[31m" << "IllegalExpressionTypeError" << "\033[m" << std::endl;
			std::abort();
		}
	};
}
