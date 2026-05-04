#include <iostream>
#include <stdexcept>

class MyVector {
	int* data;
	size_t capacity;
	size_t current_size;

	void resize() {
		capacity *= 2;

		int* new_data = new int[capacity];

		for (size_t i = 0; i < current_size; i++) {
			new_data[i] = data[i];
		}

		delete[] data;

		data = new_data;
	}

   public:
	MyVector() {
		capacity = 1;
		current_size = 0;
		data = new int[capacity];
	}

	~MyVector() { delete[] data; }

	void push_back(const int value) {
		if (current_size == capacity) {
			resize();
		}

		data[current_size] = value;
		current_size++;
	}

	void pop_back() {
		if (current_size > 0) {
			current_size--;
		}
	}

	inline const size_t get_size() const { return current_size; }

	int& operator[](const size_t index) {
		if (index < 0 || index >= current_size) {
			throw std::out_of_range("Index out of bounds");
		}
		return data[index];
	}
};

int main() {
	MyVector vec;

	for (int i = 1; i <= 5; i++) {
		vec.push_back(i * 10);
		std::cout << "pushed " << i * 10 << " size: " << vec.get_size() << "\n";
	}

	std::cout << "v[2] = " << vec[2] << "\n";

	vec.pop_back();
	std::cout << "after pop_back: " << vec.get_size() << "\n";

	return 0;
}
