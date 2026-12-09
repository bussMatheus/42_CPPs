/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mely-pan <mely-pan@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 00:35:12 by mely-pan          #+#    #+#             */
/*   Updated: 2026/12/09 16:24:55 by mely-pan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"

#include <algorithm>
#include <cctype>
#include <climits>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <sstream>
#include <stdexcept>


PmergeMe::PmergeMe() {}

PmergeMe::PmergeMe(const PmergeMe &other) : _vec(other._vec), _deq(other._deq) {}

PmergeMe&	PmergeMe::operator=(const PmergeMe &other)
{
	if (this != &other)
	{
		_vec = other._vec;
		_deq = other._deq;
	}
	return *this;
}

PmergeMe::~PmergeMe() {}

int	PmergeMe::parseNumber(const std::string &str)
{
	size_t	i = 0;

	if (str.empty() || str.size() > 10)
		throw std::runtime_error("Error");
	while (i < str.size())
	{
		if (!std::isdigit(static_cast<unsigned char>(str[i])))
			throw std::runtime_error("Error");
		i++;
	}
	long	n = std::strtol(str.c_str(), NULL, 10);

	if (n <= 0 || n > INT_MAX)
		throw std::runtime_error("Error");
	return static_cast<int>(n);
}

void	PmergeMe::validate(int argc, char **argv)
{
	size_t	count = 0;
	int		i = 1;

	while (i < argc)
	{
		std::istringstream	iss(argv[i]);
		std::string			token;

		while (iss >> token)
		{
			parseNumber(token);
			count++;
		}
		i++;
	}
	if (count == 0)
		throw std::runtime_error("Error");
}

template <typename T>
void	PmergeMe::printSequence(const std::string &label, const T &c)
{
	const	size_t	limit = 10;
	size_t			i = 0;
	typename T::const_iterator	it = c.begin();

	std::cout << label;
	while (it != c.end() && i < limit)
	{
		std::cout << " " << *it;
		it++;
		i++;
	}
	if (c.size() > limit)
		std::cout << " [...]";
	std::cout << std::endl;
}

static double	elapsedUs(std::clock_t start, std::clock_t end)
{
	return static_cast<double>(end - start) * 1000000.0 / CLOCKS_PER_SEC;
}

void	PmergeMe::run(int argc, char **argv)
{
	validate(argc, argv);

	std::clock_t	start = std::clock();
	sortVector(argc, argv);
	double			timeVec = elapsedUs(start, std::clock());

	start = std::clock();
	sortDeque(argc, argv);
	double			timeDeq = elapsedUs(start, std::clock());

	//"Before", a  sequencia original na ordem dos argumentos
	std::deque<int> before;
	int				i = 1;
	std::string			token;
	
	while (i < argc)
	{
		std::istringstream	iss(argv[i]);
		while (iss >> token)
			before.push_back(parseNumber(token));
		i++;
	}
	printSequence("Before:", before);
	printSequence("After:", _vec);
	std::cout	<< "Time to process a range of " << _vec.size()
				<< " elements with std::vector : " << timeVec << " us" << std::endl;
	std::cout	<< "Time to process a range of " << _deq.size()
				<< " elements with std::deque : " << timeDeq << " us" << std::endl;
}

// busca binaria em chain[0, bound] e insere x na posicao certa

void	PmergeMe::binaryInsertVec(std::vector<size_t> &chain, size_t x,
							size_t bound, const std::vector<int> &values)
{
	size_t	lo = 0;
	size_t	hi = bound;

	while (lo < hi)
	{
		size_t	mid = lo + (hi - lo) / 2;
		if (values[x] < values[chain[mid]])
			hi = mid;
		else
			lo = mid + 1;
	}
	chain.insert(chain.begin() + lo, x);
}

void	PmergeMe::makePairsVec(const std::vector<size_t> &idx, const std::vector<int> &values,
			std::vector<size_t> &winners, std::vector<size_t> &loserOf)
{
	for (size_t i = 0; i + 1 < idx.size(); i += 2)
	{
		size_t a = idx[i];
		size_t b = idx[i + 1];
		if (values[a] < values[b])
			std::swap(a, b);
		winners.push_back(a);
		loserOf[a] = b;
	}
}

size_t	PmergeMe::jacobsthal(size_t n)
{
	size_t	prev = 0;
	size_t	cur = 1;

	if (n == 0)
		return (0);
	for (size_t i = 1; i < n; ++i)
	{
		size_t next = cur + 2 * prev;
		prev = cur;
		cur = next;
	}
	return cur;
}

void	PmergeMe::buildChainVec(const std::vector<size_t> &idx, 
				const std::vector<size_t> &winners, const std::vector<size_t> &loserOf,
				std::vector<size_t> &chain, std::vector<size_t> &pend) 
{
	chain.push_back(loserOf[winners[0]]);
	chain.insert(chain.end(), winners.begin(), winners.end());

	for (size_t k = 0; k < winners.size(); ++k)
		pend.push_back(loserOf[winners[k]]);
	if (idx.size() % 2 == 1)
		pend.push_back(idx.back());
}

void	PmergeMe::insertPendingVec(std::vector<size_t> &chain, const std::vector<size_t> &pend,
			const std::vector<size_t> &winners, const std::vector<int> &values)
{
	size_t	prev = 1;

	for (size_t j = 3; prev < pend.size(); ++j)
	{
		size_t	cur = std::min(jacobsthal(j), pend.size()); 
		for (size_t k = cur; k > prev; --k)
		{
			size_t	bound = chain.size();
			if (k <= winners.size())
				bound = std::find(chain.begin(), chain.end(), winners[k - 1]) - chain.begin();
			binaryInsertVec(chain, pend[k - 1], bound, values);
		}
		prev = cur;
	}
}

void	PmergeMe::fordJohnsonVec(std::vector<size_t> &idx, const std::vector<int> &values)
{
	if (idx.size() < 2)
		return ;
	
	// 1 cria pares e separa
	std::vector<size_t>	winners;
	std::vector<size_t>	loserOf(values.size());
	makePairsVec(idx, values, winners, loserOf);

	fordJohnsonVec(winners, values);

	//3. main Chain
	std::vector<size_t> chain;
	std::vector<size_t>	pend;
	buildChainVec(idx, winners, loserOf, chain, pend);

	insertPendingVec(chain, pend, winners, values);
	idx = chain;
}

void	PmergeMe::sortVector(int argc, char **argv)
{
	_vec.clear();
	std::string			token;
	
	for (int i = 1; i < argc; ++i)
	{
		std::istringstream	iss(argv[i]);
		while (iss >> token)
		{
			_vec.push_back(parseNumber(token));
		}
	}
	std::vector<size_t> idx;
	for (size_t i = 0; i < _vec.size(); ++i)
		idx.push_back(i);
	fordJohnsonVec(idx, _vec);

	std::vector<int> sorted;
	for (size_t i = 0; i < idx.size(); ++i)
		sorted.push_back(_vec[idx[i]]);
	_vec.swap(sorted);
}


/* DEQUE */


void	PmergeMe::fordJohnsonDeq(std::deque<size_t> &idx, const std::deque<int> &values)
{
	if (idx.size() < 2)
		return ;
	
	std::deque<size_t>	winners;
	std::deque<size_t>	loserOf(values.size());
	makePairsDeq(idx, values, winners, loserOf);

	std::deque<size_t>	chain;
	std::deque<size_t>	pend;
	buildChainDeq(idx, winners, loserOf, chain, pend);

	insertPendingDeq(chain, pend, winners, values);

	idx = chain;
}

void	PmergeMe::makePairsDeq(const std::deque<size_t> &idx, const std::deque<int> &values,
			std::deque<size_t> &winners, std::deque<size_t> &loserOf)
{
	for (size_t i = 0; i + 1 < idx.size(); i += 2)
	{
		size_t a = idx[i];
		size_t b = idx[i + 1];
		if (values[a] < values[b])
			std::swap(a, b);
		winners.push_back(a);
		loserOf[a] = b;
	}
}

void	PmergeMe::buildChainDeq(const std::deque<size_t> &idx, const std::deque<size_t> &winners,
			const std::deque<size_t> &loserOf,
			std::deque<size_t> &chain, std::deque<size_t> &pend)
{
	chain.push_back(loserOf[winners[0]]);
	chain.insert(chain.end(), winners.begin(), winners.end());

	for (size_t k = 0; k < winners.size(); ++k)
		pend.push_back(loserOf[winners[k]]);
	if (idx.size() % 2 == 1)
		pend.push_back(idx.back());
}

void	PmergeMe::insertPendingDeq(std::deque<size_t> &chain, const std::deque<size_t> &pend,
			const std::deque<size_t> &winners, const std::deque<int> &values)
{
	size_t	prev = 1;

	for (size_t j = 3; prev < pend.size(); ++j)
	{
		size_t	cur = std::min(jacobsthal(j), pend.size());
		for (size_t k = cur; k > prev; --k)
		{
			size_t	bound = chain.size();
			if (k <= winners.size())
				bound = std::find(chain.begin(), chain.end(), winners[k - 1]) - chain.begin();
			binaryInsertDeq(chain, pend[k - 1], bound, values);
		}
		prev = cur;
	}
}

void	PmergeMe::binaryInsertDeq(std::deque<size_t> &chain, size_t x,
			size_t bound, const std::deque<int> &values)
{
	size_t	lo = 0;
	size_t	hi = bound;

	while (lo < hi)
	{
		size_t	mid = lo + (hi - lo) / 2;
		if (values[x] < values[chain[mid]])
			hi = mid;
		else
			lo = mid + 1;
	}
	chain.insert(chain.begin() + lo, x);
}

void	PmergeMe::sortDeque(int argc, char **argv)
{
	_deq.clear();
	for (int i = 1; i < argc; ++i)
	{
		std::istringstream	iss(argv[i]);
		std::string			token;
		while (iss >> token)
			_deq.push_back(parseNumber(token));
	}

	std::deque<size_t>	idx;
	for (size_t i = 0; i < _deq.size(); ++i)
		idx.push_back(i);
	fordJohnsonDeq(idx, _deq);

	std::deque<int>	sorted;
	for (size_t i = 0; i < idx.size(); ++i)
		sorted.push_back(_deq[idx[i]]);
	_deq.swap(sorted);
}
