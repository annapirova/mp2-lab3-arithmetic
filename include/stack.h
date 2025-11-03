#include <cstddef>
#include <stdexcept>
#include <algorithm>


template <typename T>
class TDynamicStack {
private:
	int top;
	size_t mem_size;
	T* pMem;

public:
	TDynamicStack() {
		top = -1;
		mem_size = 1;
		pMem = new T[mem_size];
	}


	~TDynamicStack() {
		delete[] pMem;
	}


	size_t size() const {
		return top + 1;
	}


	bool IsEmpty() const {
		return (top == -1);
	}


	void Pop() {
		if (this->IsEmpty())
			throw std::out_of_range("Index error");

		top--;
	}


	T At() {
		if (this->IsEmpty())
			throw std::out_of_range("Index error");

		return pMem[top];
	}


	void Push(const T& val) {
		if (top == mem_size - 1) {
			T* tmpMem = new T[mem_size*2];
			std::copy(pMem, pMem + mem_size, tmpMem);
			delete[] pMem;
			pMem = tmpMem;
			mem_size *= 2;
		}

		pMem[++top] = val;
	}


	void Clear() {
		top = -1;
	}
};
