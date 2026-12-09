#ifndef RPN_HPP
# define RPN_HPP

# include <list>
# include <stack>
# include <string>

class RPN
{
private:
	std::stack<int, std::list<int> >	_stack;
	static long	applyOperator(long a, long b, char op);
public:
	RPN(void);
	RPN(const RPN &other);
	RPN& operator=(const RPN &other);
	~RPN();

	int	evaluate(const std::string &expr);
};

#endif