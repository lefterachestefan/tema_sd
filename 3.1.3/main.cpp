#include <string>

struct StringHash {
	size_t operator()(const std::string& s) const {
		size_t h = 0;
		for (char c : s) {
			h = h * 31 + c;
		}
		return h;
	}
};
