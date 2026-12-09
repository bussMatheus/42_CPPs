#ifndef PMERGEME_HPP
# define PMERGEME_HPP

# include <vector>
# include <deque>
# include <string>

class PmergeMe
{
private:
	std::vector<int>	_vec;	
	std::deque<int>		_deq;
	
	int				parseNumber(const std::string &str);
	void			validate(int argc, char **argv);

	static size_t	jacobsthal(size_t n);

	void			sortVector(int argc, char **argv);
	static void		binaryInsertVec(std::vector<size_t> &chain, size_t x, 
						size_t bound, const std::vector<int> &values);
	static void		makePairsVec(const std::vector<size_t> &idx, const std::vector<int> &values,
						std::vector<size_t> &winners, std::vector<size_t> &loserOf);
	static void		buildChainVec(const std::vector<size_t> &idx, 
						const std::vector<size_t> &winners, const std::vector<size_t> &loserOf,
						std::vector<size_t> &chain, std::vector<size_t> &pend);
	static void		insertPendingVec(std::vector<size_t> &chain, const std::vector<size_t> &pend,
						const std::vector<size_t> &winners, const std::vector<int> &values);
	static void		fordJohnsonVec(std::vector<size_t> &idx, const std::vector<int> &values);
	

	void			sortDeque(int argc, char **argv);
	static void		fordJohnsonDeq(std::deque<size_t> &idx, const std::deque<int> &values);
	static void		makePairsDeq(const std::deque<size_t> &idx, const std::deque<int> &values,
						std::deque<size_t> &winners, std::deque<size_t> &loserOf);
	static void		binaryInsertDeq(std::deque<size_t> &chain, size_t x, 
						size_t bound, const std::deque<int> &values);
	static void		buildChainDeq(const std::deque<size_t> &idx, const std::deque<size_t> &winners,
						const std::deque<size_t> &loserOf,
						std::deque<size_t> &chain, std::deque<size_t> &pend);
	static void		insertPendingDeq(std::deque<size_t> &chain, const std::deque<size_t> &pend,
						const std::deque<size_t> &winners, const std::deque<int> &values);

	template <typename T>
	static void	printSequence(const std::string &label, const T &c);
public:
	PmergeMe();
	PmergeMe(const PmergeMe &other);
	PmergeMe&	operator=(const PmergeMe &other);
	~PmergeMe();

	void	run(int argc, char **argv);
};

#endif