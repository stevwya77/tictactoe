cmake_minimum_required(VERSION 3.28)

project(TicTacToe CXX)

add_executable(TicTacToe Main.cpp)

target_compile_features(TicTacToe PRIVATE cxx_std_20)