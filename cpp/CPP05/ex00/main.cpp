#include "Bureaucrat.hpp"

int main(void)
{
	std::cout << "--- Test 1: Valid Bureaucrat ---" << std::endl;
	try
	{
		Bureaucrat b1("Alice", 2);
		std::cout << b1 << std::endl;
		b1.incrementGrade();
		std::cout << "After increment: " << b1 << std::endl;
		b1.incrementGrade(); // should throw GradeTooHighException
	}
	catch (std::exception &e)
	{
		std::cout << "Caught exception: " << e.what() << std::endl;
	}

	std::cout << "\n--- Test 2: Grade too high in constructor ---" << std::endl;
	try
	{
		Bureaucrat b2("Bob", 0);
		std::cout << b2 << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Caught exception: " << e.what() << std::endl;
	}

	std::cout << "\n--- Test 3: Grade too low in constructor ---" << std::endl;
	try
	{
		Bureaucrat b3("Charlie", 151);
		std::cout << b3 << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Caught exception: " << e.what() << std::endl;
	}

	std::cout << "\n--- Test 4: Decrement below 150 ---" << std::endl;
	try
	{
		Bureaucrat b4("Diana", 149);
		std::cout << b4 << std::endl;
		b4.decrementGrade();
		std::cout << "After decrement: " << b4 << std::endl;
		b4.decrementGrade(); // should throw GradeTooLowException
	}
	catch (std::exception &e)
	{
		std::cout << "Caught exception: " << e.what() << std::endl;
	}

	return (0);
}
