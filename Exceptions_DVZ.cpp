// Exceptions.cpp : This file contains the 'main' function. Program execution begins and ends there.
// Derek Van Zandt
// CS-405: Secure Coding
// Module 4 Assignment: Exceptions

#include <iostream>
#include <exception>
#include <stdexcept>
#include <string>
#include <utility>

// Class for the custom exception. From the std::exception
// Holds an error message and overrides 'what()' to display it
class CustomApplicationException : public std::exception
{
public: 
    explicit CustomApplicationException(std::string message)
        : message_(std::move(message)) {}

    // override what () to display a the input message
    const char* what() const noexcept override
    {
        return message_.c_str();
    }

private:
    std::string message_;
};

bool do_even_more_custom_application_logic()
{
    // TODO: Throw any standard exception
    std::cout << "Running Even More Custom Application Logic." << std::endl;

    // Placed after cout statement so the above line would still print
    // Throws a standard runtime exception.
    throw std::runtime_error("More custom app logic has failed.");

    // this will never be reached.
    return true;
}

void do_custom_application_logic()
{
    // TODO: Wrap the call to do_even_more_custom_application_logic()
    //  with an exception handler that catches std::exception, displays
    //  a message and the exception.what(), then continues processing
    std::cout << "Running Custom Application Logic." << std::endl;

    // calls even more custom app logic and catches standard exptions. 
    try
    {
        if (do_even_more_custom_application_logic())
        {
            std::cout << "Even More Custom Application Logic Succeeded." << std::endl;
        }
    }
    catch (const std::exception& e)
    {
        std::cout << "Caught standard exception in 'do more custom app logic': "
            << e.what() << std::endl;
    }

    // TODO: Throw a custom exception derived from std::exception
    //  and catch it explictly in main
    std::cout << "Leaving Custom Application Logic." << std::endl;

    // added after about output statement so it would still print
    // Thows the custom exception. Passes in a message to override .what()
    throw CustomApplicationException("Custom exception: app failed");

}

float divide(float num, float den)
{
    // TODO: Throw an exception to deal with divide by zero errors using
    //  a standard C++ defined exception

    // Checks for dividing by 0. Thows invalid argument if it is found
    if (den == 0.0f)
    {
        throw std::invalid_argument("Cannot divide by zero");
    }

    return (num / den);
}

void do_division() noexcept
{
    //  TODO: create an exception handler to capture ONLY the exception thrown
    //  by divide.
    float numerator = 10.0f;
    float denominator = 0;

    // Catches invalid argument exception from divide()
    try
    {
        auto result = divide(numerator, denominator);
        std::cout << "divide " << numerator << ", " << denominator << " = " << result << std::endl;
    }
    catch (const std::invalid_argument& e)
    {
        std::cout << "Error: " << e.what() << std::endl;
    }
    
}

int main()
{
    std::cout << "Exceptions Tests!" << std::endl;

    // TODO: Create exception handlers that catch (in this order):
    //  your custom exception
    //  std::exception
    //  uncaught exception 
    //  that wraps the whole main function, and displays a message to the console.

    // Wraps the whole main function to handle exceptions
    try 
    {
        do_division();
        do_custom_application_logic();
    }
    // Handles custom exception prior to general exception
    catch (const CustomApplicationException& e)
    {
        std::cout << "From main() -- Custom app exception caught: " << e.what() << std::endl;
    }
    // General handler to catch other standar exceptions
    catch (const std::exception& e)
    {
        std::cout << "From main() -- Standard exception caught: " << e.what() << std::endl;
    }
    // Catches any unhandled exception types
    catch (...)
    {
        std::cout << "From main() -- Unknown exception caught." << std::endl;
    }
}
