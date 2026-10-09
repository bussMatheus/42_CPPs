/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mely-pan <mely-pan@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/08 00:54:26 by mely-pan          #+#    #+#             */
/*   Updated: 2026/10/09 02:23:45 by mely-pan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./Span.hpp"

int	main()
{
	Span			vec(4);
	unsigned int	lspan;
	unsigned int	sspan;
	 
	vec.addNumber(-3);
	vec.addNumber(-1);
	vec.addNumber(30);
	vec.addNumber(23);
	
	try
	{
		lspan = vec.longestSpan();
		sspan = vec.shortestSpan();
	}
	catch(std::exception& e)
	{
		std::cerr << e.what() << '\n';
	}
	std::cout << lspan << std::endl;
	std::cout << sspan << std::endl;
	
	std::cout << "\n\n" << std::endl;

	Span sp = Span(5);
	
	sp.addNumber(6);
	sp.addNumber(3);
	sp.addNumber(17);
	sp.addNumber(9);
	sp.addNumber(11);
	std::cout << sp.shortestSpan() << std::endl;
	std::cout << sp.longestSpan() << std::endl;


	Span s(10000);
	std::vector<int> numbers;
	
	for (int i = 0; i < 10000; i++)
	    numbers.push_back(i);
	
	s.addNumbers(numbers.begin(), numbers.end());

	unsigned int longestSpan = s.longestSpan();

	std::cout << longestSpan << std::endl;

	return (0);
}