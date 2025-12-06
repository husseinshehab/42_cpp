#ifndef PMERGEME_HPP
#define PMERGEME_HPP

# include <vector>
# include <utility>
# include <deque> 
# include <cstddef>
# include <stdexcept>
# include <iostream> 
# include <algorithm> 


class PmergeMe
{
	private:
		std::vector<unsigned int> 	vec;
		std::deque<unsigned int> 	deq;
		size_t 						counter;

	public:
		PmergeMe();
		PmergeMe(const PmergeMe& other);
		PmergeMe& operator=(const PmergeMe& other);
		~PmergeMe();

		const size_t&				getCounter();
		void						setInput(const std::vector<unsigned int>& input);
		const 						std::vector<unsigned int>& getVector() const;
		void						makePairs(std::vector<std::pair<unsigned int, unsigned int> > &pairs,
                        												 std::vector<unsigned int> &vec);
		void						splitMainPend(const std::vector<std::pair<unsigned int, unsigned int> >& pairs,
													std::vector<unsigned int>& main,
													std::vector<unsigned int>& pend);
		std::vector<unsigned int> 	mergeInsertVector(std::vector<unsigned int> data);
		void 						reorderPend(const std::vector<unsigned int>& main,
                           							const std::vector<unsigned int>& pend,
                           							const std::vector<unsigned int>& sortedMain,
                           							std::vector<unsigned int>& sortedPend);
		int 						binarySearchLimited(std::vector<unsigned int> &vec,
														unsigned int value,
														int high);
		void 						insertPend(std::vector<unsigned int>& main,
                          							const std::vector<unsigned int>& pend);

};

#endif
