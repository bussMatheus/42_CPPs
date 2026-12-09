/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mely-pan <mely-pan@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 00:35:41 by mely-pan          #+#    #+#             */
/*   Updated: 2026/12/09 00:35:42 by mely-pan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./RPN.hpp"

#include <cctype>
#include <climits>
#include <sstream>
#include <stdexcept>

RPN::RPN(void) {}

RPN::RPN(const RPN &other) : _stack(other._stack) {}

RPN&	RPN::operator=(const RPN &other)
{
	if (this != &other)
		_stack = other._stack;
	return *this;
}

RPN::~RPN() {}

long	RPN::applyOperator(long a, long b, char op)
{
	if (op == '+')
		return a + b;
	if (op == '-')
		return a - b;
	if (op == '*')
		return a * b;
	if (b == 0)
		throw std::runtime_error("Error");
	return a / b;
}

int	RPN::evaluate(const std::string &expr)
{
	std::istringstream	iss(expr);
	std::string			token;

	while (!_stack.empty())
		_stack.pop();
	
	while (iss >> token)
	{
		if (token.size() != 1)
			throw std::runtime_error("Error");

		char c = token[0];

		if (std::isdigit(static_cast<unsigned char>(c)))
			_stack.push(c - '0');
		else if (c == '+' || c == '-' || c == '*' || c == '/')
		{
			if (_stack.size() < 2)
				throw std::runtime_error("Error");

			long	b = _stack.top();
			_stack.pop();
			
			long	a = _stack.top();
			_stack.pop();

			long	result = applyOperator(a, b, c);

			if (result > INT_MAX || result < INT_MIN)
				throw std::runtime_error("Error");
			_stack.push(static_cast<int>(result));
		}
		else
			throw std::runtime_error("Error");
	}
	if (_stack.size() != 1)
		throw std::runtime_error("Error");
	return _stack.top();
}
