// BufferOverflow.cpp : This file contains the 'main' function. Program execution begins and ends there.
// CS 405: 2-3 Activity-Buffer Overflow Coding
// Derek Van Zandt

#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>

int main()
{
  std::cout << "Buffer Overflow Example" << std::endl;

  // TODO: The user can type more than 20 characters and overflow the buffer, resulting in account_number being replaced -
  //  even though it is a constant and the compiler buffer overflow checks are on.
  //  You need to modify this method to prevent buffer overflow without changing the account_number
  //  variable, and its position in the declaration. It must always be directly before the variable used for input.
  //  You must notify the user if they entered too much data.

 
  const std::string account_number = "CharlieBrown42"; 
  char user_input[20];
  // Forces cin to throw an exception in a failed or bad state
  std::cin.exceptions(std::istream::failbit | std::istream::badbit);
  // Set an unsiged int for the max size of the input stored in the char array
  const size_t MAX_LENGTH = 20;
 
      
  // try/catch block
  // try portion takes user input to the specific lenght that will fit in the char array
  try {
	  std::cout << "Enter a value: ";
	  std::cin.getline(user_input, MAX_LENGTH);
	  std::cout << "Input recieved: " << user_input << std::endl;
  }
  // catch block executes upon failure. Outputs message and clears the input stream
  catch (const std::ios_base::failure& e) {
	  std::cout << "Input exceeded size of " << MAX_LENGTH << " characters." << std::endl;
	  std::cin.clear();
	  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  }

  std::cout << "Account Number = " << account_number << std::endl;

  return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu
