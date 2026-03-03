#include<iostream>
#include<string>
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
		if (child_index == 0)
			return 0;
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

	bool CheckUp(int index)
	{
		
		if (index==0)
			return false;
		return true;
	}

	int GetLevel(int parrent_index)
	{
		
		return static_cast<int>(log2(parrent_index+1));
	}

	std::string GetText(int index, Heap heap,std::string& command)
	{
		std::string text;
		if (index == 0)
			text = "root";
		else if (command == "right" || command =="left" )
		{
			std::string bracket_left = "(";
			std::string bracket_right = ")";
			text = command + bracket_left + std::to_string(heap.ValueGetIndex(heap.ParrentIndex(index))) + bracket_right;
		}
		else if (command == "up")
		{
			std::string bracket_left = "(";
			std::string bracket_right = ")";

			text = command + bracket_left + std::to_string(heap.ValueGetIndex(heap.ParrentIndex(index))) + bracket_right;
		}
	
		return text;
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
		std::cout << heap.GetLevel(i)+1 <<" left (" << heap.ValueGetIndex(i) << ")  " << heap.ValueGetIndex(heap.LeftIndex(i)) << std::endl;
		if (!heap.ChecRightChicld(i))
			break;
		std::cout << heap.GetLevel(i)+1 << " right (" << heap.ValueGetIndex(i) << ")  " << heap.ValueGetIndex(heap.RightIndex(i)) << std::endl;
	}
}

enum class Command
{
	up, left, right,exit
};

Command TransformEnumClassCommand(const std::string& command)
{
	
	if (command == "right")
		return Command::right;
	else if (command == "left")
		return Command::left;
	else if (command == "up")
		return Command::up;
	return Command::exit;
}

int main()
{
	setlocale(LC_ALL, "ru");

	try
	{
		int array[] = { 1,3,6,5,9,8 };
		Heap heap(array, 6);
		Print(heap, 6);
		
		int index = 0;
		bool exit = true;
		std::string command;
		while (exit)
		{
	
			
			std::cout << "Вы находитесь здесь: " << heap.GetLevel(index) << " " << heap.GetText(index,heap, command) << " " << heap.ValueGetIndex(index) << std::endl;
			std::cout << "Введите команду: ";
			std::cin >> command;
			Command user_command = TransformEnumClassCommand(command);
			switch (user_command)
			{
			case Command::left:
				if(heap.CheckLeftChicld(index))
				{
					index = heap.LeftIndex(index);
					std::cout << "Ok" << std::endl;
				}
				else
				{
					std::cout << "Ошибка! Отсутствует правый потомок" << std::endl;
				}
				break;
			case Command::up:
				if (heap.CheckUp(index))
				{
					index = heap.ParrentIndex(index);
					std::cout << "Ok" << std::endl;
				}
				else
					std::cout << "Ошибка! Отсутствует родитель" << std::endl;
				break;
			case Command::right:
				if (heap.ChecRightChicld(index))
				{
					index = heap.RightIndex(index);
					std::cout << "Ok" << std::endl;
				}
				else
				{
					std::cout << "Ошибка! Отсутствует правый потомок" << std::endl;
				}
				break;
			case Command::exit:
				exit = false;
			}
		}
	}
	catch (std::out_of_range e)
	{
		std::cout << e.what() << std::endl;
	}
}
