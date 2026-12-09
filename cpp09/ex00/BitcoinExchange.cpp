/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mely-pan <mely-pan@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 18:08:43 by mely-pan          #+#    #+#             */
/*   Updated: 2026/11/10 04:13:03 by mely-pan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./BitcoinExchange.hpp"

#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>

BitcoinExchange::BitcoinExchange() {}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other) : _db(other._db) {}

BitcoinExchange& BitcoinExchange::operator=(const BitcoinExchange &other)
{
	if (this != &other)
		_db = other._db;
	return *this;
}

BitcoinExchange::~BitcoinExchange() {}


//removes '\r' at end, useful for windows files
std::string	BitcoinExchange::removeCR(const std::string &line)
{
	if (!line.empty() && line[line.size() - 1] == '\r')
		return line.substr(0, line.size() - 1);
	return line;
}

bool	BitcoinExchange::isValidDate(const std::string &date) const
{
	if (date.size() != 10 || date[4] != '-' || date[7] != '-')
		return false;
	for (size_t i = 0; i < date.size(); ++i)
	{
		if (i == 4 || i == 7)
			continue ;
		if (!std::isdigit(static_cast<unsigned char>(date[i])))
			return false;
	}
	
	int	year	= std::atoi(date.substr(0, 4).c_str());
	int month	= std::atoi(date.substr(5, 2).c_str());
	int day		= std::atoi(date.substr(8, 2).c_str());
	
	if (month < 1 || month > 12 || day < 1)
		return false;
		
	static const int	daysInMonths[12] = {31, 28, 31 , 30, 31, 30, 31, 31, 30, 31, 30, 31};
	int					maxDay = daysInMonths[month - 1];
	bool				leapYear = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
	
	if (month == 2 && leapYear)
		maxDay = 29;
	return (day <= maxDay);
}

bool	BitcoinExchange::parseValue(const std::string &str, double &out)
{
	size_t	i = 0;
	bool	hasDigit = false;
	bool	hasDot = false;
	
	if (i < str.size() && (str[i] == '+' || str[i] == '-'))
		++i;
	while (i < str.size())
	{
		if (std::isdigit(static_cast<unsigned char>(str[i])))
			hasDigit = true;
		else if (str[i] == '.' && !hasDot)
			hasDot = true;
		else
			return false;
		i++;
	}
	if (!hasDigit)
		return false;
	
	out = std::strtod(str.c_str(), NULL);
	return true;
}

bool	BitcoinExchange::getRate(const std::string &date, double &rate) const
{
	std::map<std::string, double>::const_iterator it = _db.lower_bound(date);

	//caso 1: data existe como está na _db
	if (it != _db.end() && it->first == date)
	{
		rate = it->second;
		return true;
	}
	//case 2: data é anterior à primeira do banco, então não há data menor
	if (it == _db.begin())
		return false;
	//case 3: 'it' aponta para a primeira data maior (ou para end()),
	// então o elemento anterior é a data menor mais próxima.
	--it;
	rate = it->second;
	return true;
}

//DB

void	BitcoinExchange::loadDatabase(const std::string &filename)
{
	std::ifstream	file(filename.c_str());
	
	if (!file.is_open())
		throw std::runtime_error("Error: could not open database.");

	std::string	line;
	
	if (!std::getline(file, line))
		throw std::runtime_error("Error: database is empty");
	
	while (std::getline(file, line))
	{
		line = removeCR(line);
		if (line.empty())
			continue ;
		
		size_t	comma = line.find(',');
		if (comma == std::string::npos)
			throw std::runtime_error("Error: invalid database line -> " + line);
		
		std::string	date = line.substr(0, comma); 
		std::string	rateStr = line.substr(comma + 1);
		double		rate;
		

		if (!isValidDate(date) || !parseValue(rateStr, rate) || rate < 0)
			throw std::runtime_error("Error: invalid database line => " + line);
		_db[date] = rate;
	}
	if (file.bad())
		throw std::runtime_error("Error: could not read database.");
	if (_db.empty())
		throw std::runtime_error("Error: database is empty.");
}

//input

void	BitcoinExchange::processInput(const std::string &filename)
{
	std::ifstream	file(filename.c_str());
	
	if (!file.is_open())
		throw std::runtime_error("Error: could not open file.");
	
	std::string line;
	bool		first = true;
	
	//precisão suficiente para valores grandes (1000 * 60000)
	// não virarem notação cientifica e para não haver 0.33141...
	std::cout << std::setprecision(10);
	while (std::getline(file, line))
	{
		line = removeCR(line);
		if (first)
		{
			first = false;
			if (line == "date | value")
				continue ;
		}
		if (line.empty())
			continue ;
		processLine(line);
	}
	if (file.bad())
		throw std::runtime_error("Error: could not read file.");
}

void	BitcoinExchange::processLine(const std::string &line)
{
	size_t	sep = line.find(" | ");
	
	if (sep == std::string::npos)
	{
		std::cerr << "Error: bad input -> " << line << std::endl;
		return;
	}
	
	std::string	date = line.substr(0, sep);
	std::string	valueStr = line.substr(sep + 3);
	double	value;
	
	if (!parseValue(valueStr, value))
	{
		std::cerr << "Error: bad input -> " << date << std::endl;
		return ;
	}
	if (value < 0)
	{
		std::cerr << "Error: not a positive number." << std::endl;
		return ;
	}
	if (value > 1000)
	{
		std::cerr << "Error: too large number." << std::endl;
		return ;
	}
	
	double	rate;
	
	if (!getRate(date, rate))
	{
		std::cerr << "Error: no data for date -> " << date << std::endl;
		return ;
	}
	
	std::cout << date << " -> " << value << " = " << value * rate << std::endl;
}

