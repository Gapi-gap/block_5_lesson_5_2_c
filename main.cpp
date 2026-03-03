#include<iostream>

//пирамида
struct Node
{
	int value;			//значение
	Node* parrennt;		//родитель
	Node* left_child;	//левое значение
	Node* right_child;	//правое значение
};

class Heap
{
public:
	Heap()
	{
		ptr = nullptr;
	}

	Heap(int* arr, int size)
	{
		this->ptr = arr;
		this->size = size;
	}

	int root()
	{
		if (size == NULL)
			throw std::out_of_range("Выход за рпеделы пирамиды");
		return ptr[0];
	}

	int ValueGetIndex(int index)
	{
		return ptr[index];
	}

	int LeftIndex(int parrent_index)
	{
		if(2*parrent_index+1>size)
			throw std::out_of_range("Выход за пределы пирамиды");
		return 2 * parrent_index + 1;
	}

	int RightIndex(int parrent_index)
	{
		if (2 * parrent_index + 2 > size)
			throw std::out_of_range("Выход за пределы пирамиды");
		return 2 * parrent_index + 2;
	}

	int ParrentIndex(int child_index)
	{
		if (child_index==0)
			throw std::out_of_range("Выход за пределы пирамиды");
		int test = child_index - 1;
		int test1 = test / 2;
		int index = static_cast<int>((child_index - 1) / 2);
		return index;
	}
	bool CheckLeftChicld(int index_parrent)
	{
		int value = 2 * index_parrent + 1;
		if (value >= size)
			return false;
		return true;
	}

	bool ChecRightChicld(int index_parrent)
	{
		int value = 2 * index_parrent + 2;
		if (value >= size)
			return false;
		return true;
	}

	int GetLevel(int parrent_index)
	{
		double test = log2(parrent_index + 1);
		return static_cast<int>(log2(parrent_index+1))+1;
	}

private:
	int* ptr;
	int size;



};


void Print(Heap& heap, int size)
{
	std::cout << "Пирамида" << std::endl;
	std::cout << 0 << " root " << heap.root() << std::endl;
	
	for (int i = 0; i < size;i++)
	{
		if (!heap.CheckLeftChicld(i))
			break;
		std::cout << heap.GetLevel(i) <<" left (" << heap.ValueGetIndex(i) << ")  " << heap.ValueGetIndex(heap.LeftIndex(i)) << std::endl;
		if (!heap.ChecRightChicld(i))
			break;
		std::cout << heap.GetLevel(i) << " right (" << heap.ValueGetIndex(i) << ")  " << heap.ValueGetIndex(heap.RightIndex(i)) << std::endl;
	}
}


int main()
{
	setlocale(LC_ALL, "ru");

	try
	{
		int array[] = { 1,3,6,5,9,8 };
		Heap heap(array, 6);
		Print(heap, 6);
		std::cout << std::endl;
		int array1[] = { 94,67,18,44,55,12,6,42 };
		Heap heap1(array1, 8);
		Print(heap1, 8);
		std::cout << std::endl;
		int array2[] = { 16,11,9,10,5,6,8,1,2,3 };
		Heap heap2(array2, 10);
		Print(heap2, 10);
		std::cout << std::endl;
	}
	catch (...)
	{

	}
}
