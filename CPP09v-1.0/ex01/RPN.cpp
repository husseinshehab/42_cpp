#include "RPN.hpp"

RPN::RPN() {}

RPN::RPN(const RPN &other) { *this = other; }

RPN &RPN::operator=(const RPN &other) {
	if (this != &other)
		this->stack = other.stack;
	return *this;
}

RPN::~RPN() {}

int RPN::evaluate(const std::string &expression) {
	while (!stack.empty())
		stack.pop();
	//Read from this string stream the next whitespace-separated word into token
	std::istringstream iss(expression);
	std::string token;

	while(iss >> token) {
		if (token.size() == 1 && std::isdigit(token[0]))
			stack.push(token[0] - '0');
		else if (token == "+" || token == "-" || token == "*" || token == "/" ) {
			//lezim two number 8 9 * mesh  5 +
			if (stack.size() < 2) {
				std::cerr << "Error" << std::endl;
				return 1;
			}
			int b = stack.top();
			stack.pop();
			int a = stack.top();
			stack.pop();

			if (token == "+")
				stack.push(a + b);
			else if (token == "-")
				stack.push(a - b);
			else if (token == "*")
				stack.push(a * b);
			else if (token == "/") {
				if (b == 0) {
						std::cerr << "Error" << std::endl;
						return 1;
					}
					stack.push(a / b);
			}
		}
		else {
			std::cerr << "Error" << std::endl;
			return 1;
		}
	}
	if (stack.size() != 1) {
		std::cerr << "Error" << std::endl;
		return 1;
	}
	std::cout << stack.top() << std::endl;
	return 0;
}
