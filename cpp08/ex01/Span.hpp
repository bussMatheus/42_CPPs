/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Span.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mely-pan <mely-pan@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/08 00:54:56 by mely-pan          #+#    #+#             */
/*   Updated: 2026/10/09 02:14:11 by mely-pan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SPAN_HPP
# define SPAN_HPP

# include <string>
# include <exception>
# include <vector>
# include <climits>
# include <iostream>
# include <algorithm>

class Span
{
private:
	std::vector<int>	_numbers;
	unsigned int		_maxSize;
public:
	Span(void);
	Span(unsigned int N);
	Span(Span const &other);
	Span &operator=(Span const &other);
	~Span(void);

	void			addNumber(int n);
	unsigned int	shortestSpan() const;
	unsigned int	longestSpan() const;

	template <typename T>
	void			addNumbers(T begin, T end);

	class MaxNumAddedException : public std::exception
	{
		virtual const char* what(void) const throw();
	};
	
	class NoSpanException : public std::exception
	{
		virtual const char* what(void) const throw();
	};
};

template <typename T>
void	Span::addNumbers(T begin, T end)
{
	while (begin != end)
	{
		addNumber(*begin);
		begin++;
	}
}

#endif