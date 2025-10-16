// Assignment2.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <random>
#include <vector>
#include "Assignment2.h"

int main()
{
	// setup being able to generate random numbers
	std::random_device rd;

	std::mt19937 gen(rd());
	std::uniform_int_distribution<> options(1, 100);

	// set up the stack
	std::vector<int> stack;

	// confirm the stack is empty
	stack.empty() ?
		std::cout << "Stack is empty\n" :
		std::cout << "Stack is not empty\n";

	// add 100 random numbers
	for (int i = 0; i < 100; i++)
	{
		int num = options(gen);
		stack.push_back(num);
	}

	// show the stack
	PrintStack(stack);

	// Pop the top number and confirm the new top number on the stack
	stack.pop_back();
	std::cout << "Popping stack" << std::endl;

	std::cout << "Top of stack " << stack.back() << std::endl;
	
	// pop everything from the stack
	int sum = 0, count = stack.size();
	while (stack.size() > 0)
	{
		sum += stack.back();
		stack.pop_back();
	}

	// show the stack is empty
	PrintStack(stack);
	std::cin;
}


/// <summary>
/// Prints the a stack using the built in vector
/// </summary>
/// <param name="numbers"></param>
void PrintStack(std::vector<int>& numbers)
{
	// check if the stack is empty
	if (numbers.size() == 0)
	{
		std::cout << "Stack is empty"<< std::endl;
		return;
	}

	// print the stack
	std::cout << "Stack:\n[";
	for (int i = 0; i < numbers.size() - 1; i++)
	{
		std::cout << numbers[i] << ", ";
	}
	std::cout << numbers[numbers.size() - 1];

	std::cout << "]" << std::endl;
}

