#ifndef STACK_HPP_INCLUDED
#define STACK_HPP_INCLUDED
#include <stdexcept>

template<typename T>
class Stack{
    int top;
    T* data;
    int capacity;
    void resize(){
        T* tempData = new T[capacity + 4];
        for(int i = 0; i < capacity; i++){
            tempData[i] = data[i];
        }
        delete[] data;
        data = tempData;
        capacity = capacity + 4;
    }
public:
    Stack(int cap){
        top = -1;
        data = new T[cap];
        capacity = cap;
    }
    ~Stack(){
        delete[] data;
    }
    void push(T value){
        if(top + 1 == capacity) resize();
        data[++top] = value;
    }
    T pop() {
        if(top <= -1) {
            throw std::runtime_error("Stack Underflow: The stack is empty!");
        }
        return data[top--];
    }
    bool isEmpty(){ return top == -1; }
};

#endif // STACK_HPP_INCLUDED
