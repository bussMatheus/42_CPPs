#include "./MutantStack.hpp"
#include <iostream>

int main()
{
	MutantStack<int>	stck;

	stck.push(4);
	stck.push(43);
	stck.push(1);
	stck.push(5);
	stck.push(3);
	stck.push(3);

	MutantStack<int>::iterator it = stck.begin();
	MutantStack<int>::iterator it2 = stck.end();

	while (it != it2)
	{
		std::cout << *it << std::endl;
		it++;
	}

	std::cout << std::endl << std::endl;
	std::cout << "Subject Test:" << std::endl;

	MutantStack<int> mstack;
	
	mstack.push(5);
	mstack.push(17);
	std::cout << mstack.top() << std::endl;
	mstack.pop();
	std::cout << mstack.size() << std::endl;
	mstack.push(3);
	mstack.push(5);
	mstack.push(737);
	//[...]
	mstack.push(0);
	MutantStack<int>::iterator itr = mstack.begin();
	MutantStack<int>::iterator ite = mstack.end();
	++itr;
	--itr;
	while (itr != ite)
	{
		std::cout << *itr << std::endl;
		++itr;
	}
	std::stack<int> s(mstack);

	return (0);
}