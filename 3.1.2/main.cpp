#include <iostream>
#include <optional>
#include <vector>

template <typename T>
class HashMap {
	struct Entry {
		T key;
		bool deleted;
	};

	std::vector<std::optional<Entry>> table;
	size_t size;
	size_t capacity;
	const double load_factor_threshold = 0.5;

	size_t get_index(const T& key) const { return std::hash<T>{}(key) % capacity; }

	size_t find_index(const T& key) const {
		size_t index = get_index(key);
		size_t start_index = index;

		do {
			if (!table[index].has_value()) {
				return (size_t)-1;
			}
			if (!table[index]->deleted && table[index]->key == key) {
				return index;
			}
			index = (index + 1) % capacity;
		} while (index != start_index);

		return (size_t)-1;
	}

	void resize(size_t new_capacity) {
		std::vector<std::optional<Entry>> old_table = std::move(table);
		const size_t old_capacity = capacity;

		capacity = new_capacity;
		table = std::vector<std::optional<Entry>>(capacity);
		size = 0;

		for (size_t i = 0; i < old_capacity; ++i) {
			if (old_table[i].has_value() && !old_table[i]->deleted) {
				insert(old_table[i]->key);
			}
		}
	}

   public:
	HashMap(size_t initial_capacity = 10)
		: table(initial_capacity), size(0), capacity(initial_capacity) {}

	void insert(const T& key) {
		if (exists(key)) {
			return;
		}

		if ((double)(size + 1) / capacity > load_factor_threshold) {
			resize(capacity * 2);
		}

		size_t index = get_index(key);
		while (table[index].has_value() && !table[index]->deleted) {
			index = (index + 1) % capacity;
		}

		table[index] = Entry{key, false};
		size++;
	}

	void erase(const T& key) {
		size_t index = find_index(key);
		if (index != (size_t)-1) {
			table[index]->deleted = true;
			size--;
		}
	}

	[[nodiscard]] bool exists(const T& key) const { return find_index(key) != (size_t)-1; }

   private:
};

int main() {
	HashMap<int> hm;

	hm.insert(1);
	hm.insert(2);
	hm.insert(11);

	std::cout << hm.exists(1) << '\n';
}
