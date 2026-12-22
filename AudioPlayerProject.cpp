// AudioPlayerProject.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include "AudioManager.hpp"

int main()
{   
    AudioManager::Get().InitializeSystem();
    std::string input;
    std::cout << "Hello World!\n";
    std::cin.get();
    return 0;
}