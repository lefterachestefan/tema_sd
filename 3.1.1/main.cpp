#include <algorithm>
#include <iostream>
#include <list>
#include <vector>

template <typename T>
class HashTable {
	std::vector<std::list<T>> table;
	size_t size;
	size_t capacity;
	const double load_factor_threshold = 0.75;

	size_t get_index(const T& key) const { return std::hash<T>{}(key) % capacity; }

	void resize(size_t new_capacity) {
		std::vector<std::list<T>> new_table(new_capacity);
		size_t old_capacity = capacity;
		capacity = new_capacity;

		for (size_t i = 0; i < old_capacity; ++i) {
			for (const auto& key : table[i]) {
				size_t new_index = get_index(key);
				new_table[new_index].push_back(key);
			}
		}

		table = std::move(new_table);
	}

   public:
	HashTable(size_t initial_capacity = 10)
		: table(initial_capacity), size(0), capacity(initial_capacity) {}

	void insert(const T& key) {
		if (exists(key)) {
			return;
		}

		if ((double)(size + 1) / capacity > load_factor_threshold) {
			resize(capacity * 2);
		}

		size_t index = get_index(key);
		table[index].push_back(key);
		size++;
	}

	void erase(const T& key) {
		size_t index = get_index(key);
		auto& bucket = table[index];
		auto it = std::find(bucket.begin(), bucket.end(), key);

		if (it != bucket.end()) {
			bucket.erase(it);
			size--;
		}
	}

	[[nodiscard]] bool exists(const T& key) const {
		const size_t index = get_index(key);
		const auto& bucket = table[index];
		return std::find(bucket.begin(), bucket.end(), key) != bucket.end();
	}
};

int main() {
	HashTable<int> ht;
	ht.insert(1);
	ht.insert(2);
	ht.insert(11);
	std::cout << "exists 1: " << ht.exists(1) << '\n';
	std::cout << "exists 2: " << ht.exists(2) << '\n';
	ht.erase(2);
	std::cout << "after erase 2, exists 2: " << ht.exists(2) << '\n';
}
