#include "PmergeMe.hpp"

int jacobsthal(int n)
{
	if (n == 0)
		return 0;
	if (n == 1)
		return 1;
	
	int prevPrev = 0;
	int prev = 1;
	int current = 0;

	//J(n) = J(n-1) + 2 J(n-2)
	//1
	//J(2) = J(1) + 2*0  => 1
	//J(3) = J(2) + 2*1 => 3
	//0,1,1,3
	//J(4) = J(3) + 2*J(2) = 3 + 2*1 => 5
	//0,1,1,3,5,11...
	// for (int i = 2; i <= n; i++)
	// {
	// 	current = prev + 2 * prevPrev;
	// 	prevPrev = prev;
	// 	prev = current;
	// }
    std::cout << "========== START: Jacobsthal Loop Debug ==========\n";

for (int i = 2; i <= n; i++)
{
    std::cout << "i = " << i 
              << " | prevPrev = " << prevPrev
              << ", prev = " << prev
              << " --> computing current = prev + 2 * prevPrev = "
              << prev << " + 2*" << prevPrev << " = ";

    current = prev + 2 * prevPrev;

    std::cout << current << "\n";

    // update values
    prevPrev = prev;
    prev = current;

    std::cout << "        Updated prevPrev = " << prevPrev
              << ", prev = " << prev << "\n";
}

std::cout << "Final Jacobsthal value = " << current << "\n";
std::cout << "========== END: Jacobsthal Loop Debug ==========\n\n";

	return current;
}

PmergeMe::PmergeMe() : counter(0) {}

PmergeMe::PmergeMe(const PmergeMe& other)
{
	this->vec = other.vec;
	this->deq = other.deq;
	this->counter = other.counter;
}

PmergeMe& PmergeMe::operator=(const PmergeMe& other)
{
	if (this != &other)
	{
		this->vec = other.vec;
		this->deq = other.deq;
		this->counter = other.counter;
	}
	return *this;
}

PmergeMe::~PmergeMe() {}

const size_t& PmergeMe::getCounter() { return counter; }

void PmergeMe::setInput(const std::vector<unsigned int>& input) {
	vec = input;//hon msh b haje ana aamal assign laanon same data 
	//hayde built-in STL method la kel l sequence containers(vector, deque, list...) to replace entire content of the container with the range of elements i pass to it
	deq.assign(input.begin(), input.end());//This works even though a and b are different container types because assign() only needs iterators.
	counter = 0;
}

const std::vector<unsigned int>& PmergeMe::getVector() const {
    return vec;
}

void PmergeMe::makePairs(std::vector<std::pair<unsigned int, unsigned int> > &pairs,
                         std::vector<unsigned int> &vec)
{
    int vector_size;
    int i;
    int a;
    int b;

    vector_size = 0;
    i = 0;
    if (vec.size() % 2 == 0)
        vector_size = vec.size();
    else
        vector_size = vec.size() - 1;

    while (i < vector_size)
    {
        a = vec[i];
        b = vec[i + 1];
        counter++;
        if (a > b)
            pairs.push_back(std::make_pair(a, b));
        else
            pairs.push_back(std::make_pair(b, a));
        i += 2;
    }
}


void PmergeMe::splitMainPend(const std::vector<std::pair<unsigned int, unsigned int> >& pairs,
	std::vector<unsigned int>& main,
	std::vector<unsigned int>& pend)
{
	main.clear();
	pend.clear();

	for(size_t i = 0;i < pairs.size(); i++)
	{
		main.push_back(pairs[i].first);
		pend.push_back(pairs[i].second);
	}
}
void PmergeMe::reorderPend(const std::vector<unsigned int>& main,
                           const std::vector<unsigned int>& pend,
                           const std::vector<unsigned int>& sortedMain,
                           std::vector<unsigned int>& sortedPend)
{
    std::cout << "========== START FUNCTION: reorderPend ==========\n";

    sortedPend.clear();

    std::cout << "main:        ";
    for (size_t i = 0; i < main.size(); ++i) std::cout << main[i] << " ";
    std::cout << "\npend:        ";
    for (size_t i = 0; i < pend.size(); ++i) std::cout << pend[i] << " ";
    std::cout << "\nsortedMain:  ";
    for (size_t i = 0; i < sortedMain.size(); ++i) std::cout << sortedMain[i] << " ";
    std::cout << "\n\n";

    for(size_t i = 0; i < sortedMain.size(); i++)
    {
        std::cout << "[i=" << i << "] looking for sortedMain[" << i 
                  << "] = " << sortedMain[i] << " in main...\n";

        for (size_t j = 0; j < main.size(); j++)
        {
            std::cout << "   checking main[" << j << "] = " << main[j];

            if (main[j] == sortedMain[i])
            {
                std::cout << "  <-- MATCH! adding pend[" << j << "] = " 
                          << pend[j] << " to sortedPend\n";

                sortedPend.push_back(pend[j]);
                break;
            }
            else
            {
                std::cout << "\n";
            }
        }
    }

    std::cout << "\nResult sortedPend: ";
    for (size_t i = 0; i < sortedPend.size(); ++i)
        std::cout << sortedPend[i] << " ";

    std::cout << "\n========== END FUNCTION: reorderPend ==========\n\n";
}

// void PmergeMe::reorderPend(const std::vector<unsigned int>& main,
//                            const std::vector<unsigned int>& pend,
//                            const std::vector<unsigned int>& sortedMain,
//                            std::vector<unsigned int>& sortedPend)
// {
// 	sortedPend.clear();

// 	for(size_t i = 0; i < sortedMain.size(); i++)
// 	{
// 		for (size_t j = 0; j < main.size(); j++)
// 		{
// 			if (main[j] == sortedMain[i])
// 			{
// 				sortedPend.push_back(pend[j]);
// 				break;
// 			}
// 		}
// 	}
// }

int PmergeMe::binarySearchLimited(std::vector<unsigned int> &vec,
                                  unsigned int value,
                                  int high)
{
    int low;
    int mid;

    if (vec.empty()) 
        return 0;

    low = 0;
    mid = 0;
    if (high >= static_cast<int>(vec.size()))
        high = static_cast<int>(vec.size()) - 1;

    while (low <= high)
    {
        counter++;
        mid = low + (high - low) / 2;
        if (static_cast<int>(vec[mid]) < static_cast<int>(value))
            low = mid + 1;
        else
            high = mid - 1;
    }
    return low;
}

void PmergeMe::insertPend(std::vector<unsigned int> &main,
                          const std::vector<unsigned int> &pend)
{
    if (pend.empty())
        return;
    std::cout << "\n==== INSERT PEND FUNCTION START ====\n";
    std::cout << "Initial MAIN: ";
    for (size_t v : main) std::cout << v << " ";
    std::cout << "\nPEND: ";
    for (size_t v : pend) std::cout << v << " ";
    std::cout << "\n";

    std::vector<size_t> order;
    std::vector<int> jacSeq;
    size_t i = 3; // ignores trivial 0,1,1

    // Build Jacobsthal sequence
    // while (true)
    // {
    //     int jNum = jacobsthal(i);
    //     if ((size_t)jNum > pend.size())
    //     {
    //         break;
    //     }
    //     jacSeq.push_back(jNum);
    //     i++;
    // }
while (true)
{
    int jNum = jacobsthal(i);

    std::cout << "i = " << i 
              << ", jacobsthal(i) = " << jNum;

    if ((size_t)jNum > pend.size())
    {
        std::cout << "  --> STOP (jNum > pend.size = " 
                  << pend.size() << ")\n";
        break;
    }

    jacSeq.push_back(jNum);

    std::cout << "  --> ADDED to jacSeq\n";

    i++;//hon brjaa bzid whad w bshuf iza akbar mn l max, 
}
    std::cout << "Jacobsthal sequence used: ";
    for (int j : jacSeq) std::cout << j << " ";
    std::cout << "\n";
    std::cout << "========== START: Building insertion order ==========\n";

for (size_t j = 0; j < jacSeq.size(); j++)
{
    int x = jacSeq[j];

    std::cout << "\n[j=" << j << "] jacSeq[" << j << "] = " << x << "\n";

    while (x > 1)
    {
        std::cout << "   Trying x = " << x << " ... ";

        if (std::find(order.begin(), order.end(), (size_t)x) == order.end())
        {
            std::cout <<x<< " isnt there ------->";
            order.push_back((size_t)x);
            std::cout << "ADDED to order\n";
        }
        else
        {
            std::cout << "ALREADY EXISTS -------> break\n";
            break;
        }

        x--;
    }
}

std::cout << "\nOrder after Jacobsthal building: ";
for (size_t i = 0; i < order.size(); i++)
    std::cout << order[i] << " ";
std::cout << "\n";

// Add remaining indices
std::cout << "\n========== Adding remaining indices ==========\n";

for (int x = (int)pend.size(); x > 0; x--)
{
    std::cout << "Checking x = " << x << " ... ";

    if (std::find(order.begin(), order.end(), (size_t)x) == order.end())
    {
        order.push_back((size_t)x);
        std::cout << "ADDED\n";
    }
    else
    {
        std::cout << "already exists\n";
    }
}

std::cout << "\nFinal order: ";
for (size_t i = 0; i < order.size(); i++)
    std::cout << order[i] << " ";

std::cout << "\n========== END building order ==========\n\n";
    // // Build insertion order
    // for (size_t j = 0; j < jacSeq.size(); j++)
    // {
    //     int x = jacSeq[j];
    //     while (x > 1)
    //     {
    //         if (std::find(order.begin(), order.end(), (size_t)x) == order.end())
    //             order.push_back((size_t)x);
    //         else
    //             break;
    //         x--;
    //     }
    // }

    // // Add remaining indices
    // for (int x = (int)pend.size(); x > 0; x--)
    //     if (std::find(order.begin(), order.end(), (size_t)x) == order.end())
    //         order.push_back((size_t)x);

    std::cout << "FINAL INSERT ORDER: ";
    for (size_t idx : order) std::cout << idx << " ";
    std::cout << "\n";

    // Insert smallest pend at front
    std::cout << "Insert pend[0] = " << pend[0] << " at front.\n";
    main.insert(main.begin(), pend[0]);

    std::cout << "Main after inserting first element: ";
    for (size_t v : main) std::cout << v << " ";
    std::cout << "\n";

    size_t highLimit = 3;
    std::cout << "Initial highLimit = " << highLimit << "\n";

    for (size_t idx = 0; idx < order.size(); idx++)
    {
        if (order[idx] == 1)
            continue;

        // Expand search window
        if (idx > 0 && order[idx] > order[idx - 1])
        {
            size_t old = highLimit;
            highLimit = 2 * highLimit + 1;
            std::cout << "EXPAND WINDOW: order[" << idx 
                      << "]=" << order[idx] 
                      << " > previous ---> highLimit " 
                      << old << " → " << highLimit << "\n";
        }

        size_t pendIndex = order[idx] - 1;
         std::cout << "order[" << idx <<"]"<<order[idx]<<std::endl;
        // Calculate hiParam
        int hiParam;
        if (highLimit - 1 > main.size())
            hiParam = main.size();
        else
            hiParam = highLimit - 1;

        std::cout << "\n--- INSERTING pend[" << pendIndex 
                  << "] = " << pend[pendIndex] << " ---\n";
        std::cout << "Search window = [0.." << hiParam << "]\n";

        size_t pos = binarySearchLimited(main, pend[pendIndex], hiParam);

        std::cout << "binarySearchLimited returned position = " << pos << "\n";

        main.insert(main.begin() + pos, pend[pendIndex]);

        std::cout << "MAIN NOW: ";
        for (size_t v : main) std::cout << v << " ";
        std::cout << "\n";
    }

    std::cout << "==== INSERT PEND FUNCTION END ====\n\n";
}

// void PmergeMe::insertPend(std::vector<unsigned int> &main,
//                           const std::vector<unsigned int> &pend)
// {
// 	if (pend.empty())
// 		return;

// 	std::vector<size_t> order;
// 	std::vector<int>    jacSeq;
// 	size_t              i = 3; //ignores trivial 0,1,1

// 	while (true)
// 	{
// 		int jNum = jacobsthal(i);
// 		if ((size_t)jNum > pend.size())
// 			break;
// 		jacSeq.push_back(jNum);
// 		i++;
// 	}

// 	for (size_t j = 0; j < jacSeq.size(); j++)
// 	{
// 		int x = jacSeq[j];
// 		while (x > 1)
// 		{
// 			if (std::find(order.begin(), order.end(), (size_t)x) == order.end())
// 				order.push_back((size_t)x);
// 			else
// 				break;
// 			x--;
// 		}
// 	}

// 	for (int x = (int)pend.size(); x > 0; x--)
// 	{
// 		if (std::find(order.begin(), order.end(), (size_t)x) == order.end())
// 			order.push_back((size_t)x);
// 	}

// 	//hay l wahide l madmune pend[0] eno akiid azghar men kel l main laena azghar men azghar wehde bel main
// 	main.insert(main.begin(), pend[0]);

// 	//initializing search window
// 	//goal to insert all pend elements into main with as few comparisons as possible
// 	//window means i can only binary search the first 3 elements of main
// 	//that is because pend elements only need to be compared against a small prefix
// 	//it reduces comparisons early on
// 	size_t highLimit = 3;
// 	for (size_t idx = 0; idx < order.size(); idx++)
// 	{
// 		//already inserted pend[0]
// 		if (order[idx] == 1)
// 			continue;

// 		//expansion of search window
// 		////eza mshina from a smaller pend-index to a bigger one, expand search range
// 		//la2en larger elements belong further in the main
// 		if (idx > 0 && order[idx] > order[idx - 1])
// 			highLimit = 2 * highLimit + 1;

// 		// pend element to insert
// 		size_t pendIndex = order[idx] - 1;
// 		size_t pos;
// 		//hayda max search index
// 		int    hiParam;

// 		//ma fina net5ata l limit(actual size of main)
// 		//-1 laen highLimit huwe count(bade msln 7 elements) fa ana bade max index(minus 1)
// 		if (highLimit - 1 > main.size())
// 			hiParam = main.size();
// 		else
// 			hiParam = highLimit - 1;

// 		pos = binarySearchLimited(main, pend[pendIndex], hiParam);
// 		main.insert(main.begin() + pos, pend[pendIndex]);
// 	}
// }

void printVector(const std::string& name, const std::vector<unsigned int>& v) {
    std::cout << name << ": [ ";
    for (size_t i = 0; i < v.size(); i++)
        std::cout << v[i] << " ";
    std::cout << "]\n";
}

void printPairs(const std::string& name, const std::vector<std::pair<unsigned int, unsigned int> > & p) {
    std::cout << name << ": [ ";
    for (size_t i = 0; i < p.size(); i++)
        std::cout << "(" << p[i].first << "," << p[i].second << ") ";
    std::cout << "]\n";
}

std::vector<unsigned int> PmergeMe::mergeInsertVector(std::vector<unsigned int> data)
{

    std::cout << "\n=== mergeInsertVector CALLED ===\n";
    printVector("Input data", data);

    if (data.size() <= 1) {
        std::cout << "Base case reached. Returning.\n";
        return data;
    }

    std::vector<std::pair<unsigned int, unsigned int> > pairs;
    makePairs(pairs, data);

    printPairs("Pairs", pairs);

    bool hasOdd = (data.size() % 2 != 0);
    unsigned int oddValue = 0;
    if (hasOdd) {
        oddValue = data.back();
        std::cout << "Odd value detected: " << oddValue << "\n";
    }

    std::vector<unsigned int> main;
    std::vector<unsigned int> pend;
    splitMainPend(pairs, main, pend);

    printVector("Main (big numbers)", main);
    printVector("Pend (small numbers)", pend);

    std::vector<unsigned int> sortedMain = mergeInsertVector(main);

    printVector("Sorted main after recursion", sortedMain);

    std::vector<unsigned int> sortedPend;
    reorderPend(main, pend, sortedMain, sortedPend);


    if (hasOdd) {
        sortedPend.push_back(oddValue);
        std::cout << "Added odd value to sortedPend"<<std::endl;
    }

    insertPend(sortedMain, sortedPend);

    printVector("Final sorted result", sortedMain);
    std::cout << "=== END OF mergeInsertVector ===\n\n";
    return sortedMain;
}



// std::vector<unsigned int> PmergeMe::mergeInsertVector(std::vector<unsigned int> data)
// {
// 	if (data.size() <= 1)
// 		return data;

// 	std::vector <std::pair<unsigned int, unsigned int> > pairs;//vector of pairs
// 	makePairs(pairs, data);//send the data vector and fill the pair vector with the pair(element) being sorted a>b awwal wahad akbar

// 	bool hasOdd = (data.size() % 2 != 0);//here lets check the number of the input
// 	unsigned int oddValue ;
// 	if (hasOdd)
// 		oddValue  = data.back();

// 	std::vector<unsigned int> main;
// 	std::vector<unsigned int> pend;
// 	splitMainPend(pairs, main, pend);//here lets split the pairs  the first(l kbir) goes to the main and the second goes to the pend (lsghir) 

// 	std::vector<unsigned int> sortedMain = mergeInsertVector(main);// recursive call the base case is when the size is 1

// 	std::vector<unsigned int> sortedPend;//hon 3arrafna l sorted pend 
// 	reorderPend(main, pend, sortedMain, sortedPend);//hon i pass the 4 arguments to sort the pend aa ases l sorted main 

// 	if (hasOdd)
// 		sortedPend.push_back(oddValue);

// 	insertPend(sortedMain, sortedPend);

// 	return sortedMain;
// }
