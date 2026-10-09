/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mely-pan <mely-pan@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/08 00:55:07 by mely-pan          #+#    #+#             */
/*   Updated: 2026/10/08 00:55:08 by mely-pan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./easyfind.hpp"
#include <vector>
#include <list>
#include <iostream>

int	main()
{
	std::vector<int> vectr;
	std::vector<int>::const_iterator it;

	vectr.push_back(1);
	vectr.push_back(14);
	vectr.push_back(21);
	vectr.push_back(4);
	vectr.push_back(53);

	try
	{
		std::cout << "----- VECTOR FOUND CASE -----" << std::endl;

		it = easyfind(vectr, 4);
		std::cout << *it << std::endl;
		std::cout << "----------------------" << std::endl;

		std::cout << "----- VECTOR ERROR CASE -----" << std::endl;

		it = easyfind(vectr, 34);
		std::cout << *it << std::endl;
		std::cout << "----------------------" << std::endl;
	}
	catch(std::exception& e)
	{
		std::cerr << e.what() << '\n';
	}


	std::list<int> lst;

	lst.push_back(10);
	lst.push_back(30);
	lst.push_back(40);
	lst.push_back(50);
	lst.push_back(110);

	std::list<int>::const_iterator lstit;

	std::cout << "\n\n";

	try
	{
		std::cout << "----- LIST FOUND CASE -----" << std::endl;

		lstit = easyfind(lst, 10);
		std::cout << *lstit << std::endl;
		std::cout << "----------------------" << std::endl;

		std::cout << "----- LIST ERROR CASE -----" << std::endl;

		lstit = easyfind(lst, 34);
		std::cout << *lstit << std::endl;
		std::cout << "----------------------" << std::endl;
	}
	catch(std::exception& e)
	{
		std::cerr << e.what() << '\n';
	}

	std::list<int> emptyList;
	
	std::cout << "\n\n";

	try
	{
		std::cout << "----- EMPTY LIST CASE -----" << std::endl;
	    easyfind(emptyList, 42);
	}
	catch (std::exception &e)
	{
	    std::cerr << e.what() << '\n';
	}

	return 0;
}