/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Span.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mely-pan <mely-pan@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/08 00:54:49 by mely-pan          #+#    #+#             */
/*   Updated: 2026/10/09 01:47:01 by mely-pan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./Span.hpp"

Span::Span(void) : _maxSize(0) {}

Span::Span(unsigned int n) : _maxSize(n) {}

Span::Span(Span const &other) : _numbers(other._numbers), _maxSize(other._maxSize) {}


Span	&Span::operator=(Span const &other)
{
	if (this != &other)
	{
		_numbers = other._numbers;
		_maxSize = other._maxSize;
	}
	return *this;
}

Span::~Span() {}

const char* Span::MaxNumAddedException::what(void) const throw()
{
	return "Max number of elements reached.";
}

const char* Span::NoSpanException::what(void) const throw()
{
	return "There is no span.";
}

void	Span::addNumber(int n)
{
	try
	{
		if (_numbers.size() >= _maxSize)
			throw MaxNumAddedException();
		_numbers.push_back(n);
	}
	catch(std::exception& e)
	{
		std::cerr << e.what() << '\n';
	}
}

unsigned int	Span::shortestSpan() const
{
	if (_numbers.size() < 2)
		throw NoSpanException();
	std::vector<int> copy = _numbers;
	
	sort(copy.begin(), copy.end());
	std::vector<int>::const_iterator	it = copy.begin();
	std::vector<int>::const_iterator	it2 = it + 1;
	unsigned int						sspan = INT_MAX;
	unsigned int						current;
	
	while (it2 != copy.end())
	{
	    current = *it2 - *it;
	    if (current < sspan)
	        sspan = current;
	    ++it;
	    ++it2;
	}
	return (sspan);
}

unsigned int	Span::longestSpan() const
{
	if (_numbers.size() < 2)
		throw NoSpanException();
	
	int	biggest = INT_MIN;
	int	shortest = INT_MAX;
	std::vector<int>::const_iterator it;

	for(it = _numbers.begin(); it != _numbers.end(); it++)
	{
		if (biggest < *it)
			biggest = *it;
		if (shortest > *it)
			shortest = *it;
	}
	if (shortest < 0)
		return (biggest + -(shortest));
	return (biggest - shortest);
}