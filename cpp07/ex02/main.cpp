#include "./Array.hpp"
#include <iostream>

int main(void)
{
	Array<int> empty;
	unsigned int	i;

	std::cout << "EMPTY ARRAY" << std::endl << empty.size() << std::endl;

	try
	{
		std::cout << "empty: " <<  empty[0] << std::endl;
	}
	catch(std::exception& e)
	{
		std::cout << "Exception: " << e.what() << '\n';
	}
	std::cout << std::endl;

	std::cout << "----- Int Array -----" << std::endl;
	Array<int> numbers(5);

	std::cout << "numbers size: " << numbers.size() << std::endl;

	for (i = 0; i < numbers.size(); i++)
	{
		std::cout << "numbers[" << i << "] = " << numbers[i] << std::endl;
	}
	numbers[0] = 12;
	numbers[1] = 22;
	numbers[2] = 32;
	numbers[3] = 42;
	numbers[4] = 52;

	std::cout << "------ Modificated Int Array ------" << std::endl;
	for (i = 0; i < numbers.size(); i++)
		std::cout << "numbers[" << i << "] = " << numbers[i] << std::endl;
	std::cout << std::endl;

	std::cout << "----- Copy constructor-----" << std::endl;
	Array<int> copy(numbers);
	
	copy[0] = 999;
	std::cout << "numbers[0] = " << numbers[0] << std::endl;
	std::cout << "copy[0] = " << copy[0] << std::endl;
	std::cout << "numbers[1] = " << numbers[1] << std::endl;
	std::cout << "copy[1] = " << copy[1] << std::endl;

	std::cout << std::endl;

	std::cout << "---- Assigment Operator ----" << std::endl;
	Array<int> assigned;

	assigned = numbers;
	assigned[1] = 777;

	std::cout << "numbers[1] = " << numbers[1] << std::endl;
	std::cout << "assigned[1] = " << assigned[1] << std::endl;
	std::cout << "numbers[2] = " << numbers[2] << std::endl;
	std::cout << "assigned[2] = " << assigned[2] << std::endl;

	std::cout << std::endl;

	std::cout << "===== STRING ARRAY =====" << std::endl;
	Array<std::string> words(3);

	words[0] = "this";
	words[1] = "kinda";
	words[2] = "cool";
	for (i = 0; i < words.size(); i++)
		std::cout << "words[" << i << "] = " << words[i] << std::endl;

	std::cout << std::endl;

	std::cout << "----- OUT OF BOUNDS ------" << std::endl;
	try
	{
		std::cout << numbers[10] << std::endl;
	}
	catch(std::exception& e)
	{
		std::cout << "Exception:" << e.what() << std::endl;
	}
	
	return (0);
}