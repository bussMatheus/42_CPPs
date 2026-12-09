/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mely-pan <mely-pan@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 18:08:48 by mely-pan          #+#    #+#             */
/*   Updated: 2026/11/10 04:12:54 by mely-pan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BITCOIN_EXCHANGE_HPP
# define BITCOIN_EXCHANGE_HPP

# include <string>
# include <map>

class BitcoinExchange
{
private:
	std::map<std::string, double>	_db;

	std::string						removeCR(const std::string &line);
	bool							isValidDate(const std::string &date) const;
	bool							parseValue(const std::string &str, double &out);
	bool							getRate(const std::string &date, double &rate) const;
public:
	BitcoinExchange(void);
	BitcoinExchange(const BitcoinExchange &other);
	BitcoinExchange&	operator=(const BitcoinExchange &other);
	~BitcoinExchange();
	
	
	void	loadDatabase(const std::string &filename);
	void	processLine(const std::string &line);
	void	processInput(const std::string &filename);
};

#endif