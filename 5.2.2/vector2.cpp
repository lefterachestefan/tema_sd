#include <cstdlib>
#include <ctime>
#include <iostream>
#include <vector>

class RandomBag {
	std::vector<int> data;

   public:
	RandomBag() { srand(time(nullptr)); }

	void insert(const int x) { data.push_back(x); }

	void pop_random() {
		if (data.empty()) {
			std::cout << "structure empty :(\n";
			return;
		}
		const int random_index = rand() % data.size();
		const int value_to_pop = data[random_index];
		data[random_index] = data.back();
		data.pop_back();
		std::cout << "popped: " << value_to_pop << "\n";
	}

	const size_t size() const { return data.size(); }
};

int main() {
	RandomBag bag;

	bag.insert(10);
	bag.insert(20);
	bag.insert(30);
	bag.insert(40);
	bag.insert(50);

	while (bag.size() > 0) {
		bag.pop_random();
	}

	return 0;
}
