// # Console Geography Quiz Game (C++)

// A command-line quiz application built in C++ that tests basic knowledge of country and Indian state capitals.

// ## Timeline
// - **Started:** 25th
// - **Completed:** 27th

// ## Features
// - Six capital-city questions covering countries and Indian states.
// - Immediate right or wrong feedback after each user response.
// - Built using standard C++ libraries (`<iostream>` and `<string>`).

// ## How to Run
// 1. Compile the source file using a C++ compiler:
//    ```bash
//    g++ main.cpp -o quiz
#include<iostream>
#include<string>
#include<vector>
int main(){

std::string  question1 = "what is india ceptal"; 
std::string  question2 = "what is bihar ceptal"; 
std::string  question3 = "what is up ceptal"; 
std::string  question4 = "what is punjab ceptal"; 
std::string  question5 = "what is england ceptal"; 
std::string  question6 = "what is Pakistan ceptal"; 
std::string  answer1 = "delhi";
std::string  answer2 = "patna";
std::string  answer3 = "lucknow";
std::string  answer4 = "chandigarh";
std::string  answer5 = "London";
std::string  answer6 = "islamabad";
std::string  user_answer;


//question1
std::cout<<question1<<"\n";
std::cin>>user_answer;
if (user_answer == answer1) {
    std::cout << "yes you are correct\n";
} else {
    std::cout << "no you are wrong\n";
}
//question2
std::cout<<question2<<"\n";
std::cin>>user_answer;
if (user_answer == answer2) {
    std::cout << "yes you are correct\n";
} else {
    std::cout << "no you are wrong\n";
}
//question3
std::cout<<question3<<"\n";
std::cin>>user_answer;
if (user_answer == answer3) {
    std::cout << "yes you are correct\n";
} else {
    std::cout << "no you are wrong\n";
}
//question4
std::cout<<question4<<"\n";
std::cin>>user_answer;
if (user_answer == answer4) {
    std::cout << "yes you are correct\n";
} else {
    std::cout << "no you are wrong\n";
}
//question5
std::cout<<question5<<"\n";
std::cin>>user_answer;
if (user_answer == answer5) {
    std::cout << "yes you are correct\n";
} else {
    std::cout << "no you are wrong\n";
}
//question6
std::cout<<question6<<"\n";
std::cin>>user_answer;
if (user_answer == answer6) {
    std::cout << "yes you are correct\n";
} else {
    std::cout << "no you are wrong\n";
}
}
