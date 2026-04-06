#pragma once
#include <vector>
#include <iostream>
#include <memory>

template <typename T>
concept lambda = requires { &T::operator(); };

template<typename T>
concept Function = std::is_function_v<std::remove_pointer_t<std::remove_reference_t<T>>> || lambda<T>;

class Scheduler;

class ITask {
public:
    virtual ~ITask() {}
    virtual void execute() = 0;
};

template <class Z, class T, class Y>
class Task : public ITask {
private:

    class ICallable {
    public:
        virtual ~ICallable() {}
        virtual Z call(T data1, Y data2) = 0;
        virtual Z call(T data1) = 0;
    };

    template<typename Func>
    class Callable2 : public ICallable {
    private:
        Func f;
    public:
        Callable2(Func&& f) : f(f) {}

        Z call(T data1, Y data2) override {
            return f(data1, data2);
        }

        Z call(T data1) override {}
    };

    template<typename Func>
    class Callable1 : public ICallable {
    private:
        Func f;
    public:
        Callable1(Func&& f) : f(f) {}

        Z call(T data1, Y data2) override {}

        Z call(T data1) override {
            return f(data1);
        }
    };

    T data1{};
    Y data2{};
    Task* task1{};
    Task* task2{};
    bool is_d1{};
    bool is_d2{};
    bool is_t1{};
    bool is_t2{};
    bool is_executed{};
    std::unique_ptr<ICallable> function;
    Z result{};

public:
    friend Scheduler;

    template <class Func>
    Task(T data1, Y data2, Func&& func) : data1(data1), data2(data2) {
        function = std::make_unique<Callable2<Func>>(std::forward<Func>(func));
        is_d1 = true;
        is_d2 = true;
    }

    template <class Func>
    Task(T data1, Task* task2, Func&& func) : data1(data1), task2(task2) {
        function = std::make_unique<Callable2<Func>>(std::forward<Func>(func));
        is_d1 = true;
        is_t2 = true;
    }

    template <class Func>
    Task(Task* task1, Y data2, Func&& func) : data2(data2), task1(task1) {
        function = std::make_unique<Callable2<Func>>(std::forward<Func>(func));
        is_t1 = true;
        is_d2 = true;
    }

    template <class Func>
    Task(Task* task1, Task* task2, Func&& func) : task1(task1), task2(task2) {
        function = std::make_unique<Callable2<Func>>(std::forward<Func>(func));
        is_t1 = true;
        is_t2 = true;
    }

    template <class Func>
    Task(Task* task1, Func&& func) : task1(task1) {
        function = std::make_unique<Callable1<Func>>(std::forward<Func>(func));
        is_t1 = true;
    }

    template <class Func>
    Task(T data1, Func&& func) : data1(data1) {
        function = std::make_unique<Callable1<Func>>(std::forward<Func>(func));
        is_d1 = true;
    }

    void execute() override {
        if(is_executed) {
            return;
        }
        if(is_d1 && is_d2) {
            result = function->call(data1, data2);
        } else if (is_d1 && is_t2) {
            task2->execute();
            auto temp = task2->result;
            result = function->call(data1, temp);
        } else if (is_t1 && is_d2) {
            task1->execute();
            auto temp = task1->result;
            result = function->call(temp, data2);
        } else if (is_t1 && is_t2) {
            task1->execute();
            task2->execute();
            auto temp1 = task1->result;
            auto temp2 = task2->result;
            result = function->call(temp1, temp2);
        } else if (is_d1) {
            result = function->call(data1);
        } else if (is_t1) {
            task1->execute();
            auto temp = task1->result;
            result = function->call(temp);
        } else {
            std::cerr << "SOMETHING WRONG";
            exit(EXIT_FAILURE);
        }
        is_executed = true;
    }
};

class Scheduler {
private:
    std::vector<ITask*> tasks;
public:
    ~Scheduler() {
        for(auto& it : tasks) {
            delete it;
        }
    }
    template <class T, class Y, class Z, Function Func>
    Task<T, Y, Z>* add(Func func, Y data1, Z data2) {
        auto new_task = new Task<T, Y, Z>(data1, data2, func);
        tasks.push_back(std::move(new_task));
        return new_task;
    }

    template <class T, class Y, class Z, Function Func>
    Task<T, Y, Z>* add(Func func, Y data1, Task<T, Y, Z>* task1) {
        auto new_task = new Task<T, Y, Z>(data1, task1, func);
        tasks.push_back(new_task);
        return new_task;
    }

    template <class T, class Y, class Z, Function Func>
    Task<T, Y, Z>* add(Func func, Task<T, Y, Z>* task1, Y data1) {
        auto new_task = new Task<T, Y, Z>(task1, data1, func);
        tasks.push_back(new_task);
        return new_task;
    }

    template <class T, class Y, class Z, Function Func>
    Task<T, Y, Z>* add(Func func, Task<T, Y, Z>* task1, Task<T, Y, Z>* task2) {
        auto new_task = new Task<T, Y, Z>(task1, task2, func);
        tasks.push_back(new_task);
        return new_task;
    }

    template <class T, class Y, class Z, Function Func>
    Task<T, Y, Z>* add(Func func, Task<T, Y, Z>* task1) {
        auto new_task = new Task<T, Y, Z>(task1, func);
        tasks.push_back(new_task);
        return new_task;
    }

    template <class T, class Y, class Z, Function Func>
    Task<T, Y, Z>* add(Func func, Y data1) {
        auto new_task = new Task<T, Y, Z>(data1, func);
        tasks.push_back(new_task);
        return new_task;
    }

    template <class T, class Y, class Z>
    Task<T, Y, Z>* GetFutureResult(Task<T, Y, Z>* task) {
        return task;
    }
    
    void ExecuteAll() {
        for(auto& task : tasks) {
            task->execute();
        }
    }

    template <class P, class T, class Y, class Z>
    P GetResult(Task<T, Y, Z>* task) {
        task->execute();
        return static_cast<P>(task->result);
    }
};