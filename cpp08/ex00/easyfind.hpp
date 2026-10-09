/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   easyfind.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mely-pan <mely-pan@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/08 00:55:01 by mely-pan          #+#    #+#             */
/*   Updated: 2026/10/08 00:55:02 by mely-pan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EASYFIND_HPP
# define EASYFIND_HPP

# include <exception>
# include <algorithm>


class OutOfBoundsException : public std::exception
{
	public:
		virtual const char* what(void) const throw()
		{
			return "Error: Out of Bounds.";
		}
};

template <typename T>
typename T::const_iterator easyfind(const T &container, int n)
{
	typename T::const_iterator it;
	
	it = std::find(container.begin(), container.end(), n);
	if (it == container.end())
		throw OutOfBoundsException();
	return it;
}

#endif