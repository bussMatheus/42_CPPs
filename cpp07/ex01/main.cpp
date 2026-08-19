#include "iter.hpp"
#include <iostream>

template <typename T>
void	printElement(T const &element)
{
	std::cout << element << std::endl;
}

void	incrementInt(int &n)
{
	n++;
}

void	toUpperChar(char &c)
{
	if (c >= 'a' && c <= 'z')
		c -= 32;
}

int main()
{
	int	numbers[] = {1, 2, 3, 4, 5};
	std::string words[] = {"hello", "cpp", "yummers"};
	char	letters[] = {'a', 'b', 'C', 'd'};

	std::cout << "Original numbers: " << std::endl;
	iter(numbers, 5, printElement<int>);

	std::cout << "Incremented numbers: " << std::endl;
	iter(numbers, 5, incrementInt);
	iter(numbers, 5, printElement<int>);

	std::cout << "Words: " << std::endl;
	iter(words, 3, printElement<std::string>);

	std::cout << "Letters: " << std::endl;
	iter(letters, 4, printElement<char>);

	std::cout << "Letters Uppercase: " << std::endl;
	iter(letters, 4, toUpperChar);
	iter(letters, 4, printElement<char>);

	const int	constNumbers[] = {1, 30, 2};
	std::cout << "Const numbers:" << std::endl;
	iter(constNumbers, 3, printElement<int>);

	return (0);
}