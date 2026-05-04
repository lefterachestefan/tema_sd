#include <iostream>
#include <list>
#include <unordered_map>
#include <utility>

class LRUCache {
	size_t capacity;
	std::list<std::pair<int, int>> cache_list;
	std::unordered_map<int, std::list<std::pair<int, int>>::iterator> cache_map;

   public:
	LRUCache(const size_t k) : capacity(k) {}

	int get(const int x) {
		auto it = cache_map.find(x);

		if (it == cache_map.end()) {
			return -1;
		}

		cache_list.splice(cache_list.begin(), cache_list, it->second);

		return it->second->second;
	}

	void put(const int x, const int y) {
		auto it = cache_map.find(x);

		if (it != cache_map.end()) {
			it->second->second = y;
			cache_list.splice(cache_list.begin(), cache_list, it->second);
			return;
		}

		if (cache_map.size() == capacity) {
			const int lru_key = cache_list.back().first;

			cache_map.erase(lru_key);
			cache_list.pop_back();
		}

		cache_list.push_front({x, y});

		cache_map[x] = cache_list.begin();
	}
};

int main() {
	LRUCache lru(2);

	lru.put(1, 10);
	lru.put(2, 20);

	std::cout << "get 1: " << lru.get(1) << '\n';

	lru.put(3, 30);

	std::cout << "get 2: " << lru.get(2) << '\n';

	lru.put(4, 40);

	std::cout << "get 1: " << lru.get(1) << '\n';
	std::cout << "get 3: " << lru.get(3) << '\n';
	std::cout << "get 4: " << lru.get(4) << '\n';

	return 0;
}
