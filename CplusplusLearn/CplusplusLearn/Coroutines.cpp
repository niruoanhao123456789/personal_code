#include <iostream>
#include <coroutine>
#include <string>
#include <vector>
#include <thread>
#include <chrono>
// c++23支持的
#include <generator>

using namespace std;

// 协程
// 协程是⼀个可以暂停执⾏并在之后恢复执⾏的函数
// 协程：调⽤ -> 执⾏到  co_await ,  co_yield ,  co_return  -> 暂停（挂起），保存当前状态
// （局部变量、执⾏位置等）->之后某个时刻被恢复，从暂停点继续执⾏->最终执⾏到co_return  结束

// 线程切换的代价很⾼，需要上下⽂切换，陷⼊内核态，保存所有寄存器、更新⻚表等。
// ⽽C++20协程的上下⽂切换代价极低，纯粹在⽤⼾态进⾏，只需保存 / 恢复少量寄存器

// C++20 的协程是⽆栈协程，这意味着暂停时只保存协程帧(程序计数器、局部对象、Promise对象等)，
// ⽽不是整个调⽤栈。这使得它们⾮常轻量，但意味着在协程内暂停时，其调⽤者也会被暂停

// 当⼀个函数包含 co_await/co_yield/co_return 任意⼀个关键字时，它就是协程。
// co_await expression  ⽤于暂停执⾏直到恢复
// co_yield expression  ⽤于暂停执⾏并返回⼀个值
// co_return expression  ⽤于完成执⾏并返回⼀个值
// 编译器会将这个函数转换为⼀个状态机，关键在于，协程的⾏为由其返回类型（称为 Promise 类型）控制。

//// 1. 协程的返回类型
//struct Generator {
//    // 2. 核心：promise_type
//    struct promise_type {
//        int current_value; // 用于存储产出的值
//
//        // 2a. 创建返回值对象
//        Generator get_return_object() {
//            return Generator{ std::coroutine_handle<promise_type>::from_promise(*this) };
//        }
//        // 2b. 初始挂起：选择挂起，让协程惰性执行
//        std::suspend_always initial_suspend() { return {}; }
//        // 2c. 最终挂起：选择挂起，我们需要手动销毁
//        std::suspend_always final_suspend() noexcept { return {}; }
//        // 2d. 处理 co_yield
//        std::suspend_always yield_value(int value) {
//            current_value = value;
//            return {}; // 产出后总是挂起
//        }
//        // 2e. 处理 co_return; (无值返回)
//        void return_void() {}
//        // 2f. 处理异常
//        void unhandled_exception() { std::terminate(); }
//    };
//
//    // 3. Generator 类本身的成员
//    // 协程句柄，用于从外部控制协程
//    std::coroutine_handle<promise_type> handle;
//
//    // 构造函数和析构函数
//    explicit Generator(std::coroutine_handle<promise_type> h) : handle(h) {}
//    ~Generator() {
//        if (handle) handle.destroy(); // 负责销毁协程帧
//    }
//
//    // 4. 提供给外部的API
//    // 获取当前值
//    int value() const {
//        return handle.promise().current_value;
//    }
//    // 恢复执行直到下一个co_yield或结束
//    bool next() {
//        if (!handle.done()) {
//            handle.resume();
//        }
//        return !handle.done();
//    }
//};
//
//// 使用这个生成器的协程函数
//Generator range(int start, int end) {
//    for (int i = start; i < end; ++i) {
//        co_yield i; // 这会调用 promise.yield_value(i)
//    }
//    // 协程结束，调用 promise.return_void()
//}
//
//int main() {
//    auto gen = range(1, 5); // 创建协程，initial_suspend挂起，此时协程未执行
//
//    while (gen.next()) {    // 恢复协程，协程执行到co_yield处挂起
//        std::cout << gen.value() << " "; // 从promise中获取产出的值
//    }
//    // 输出: 1 2 3 4
//}

// 协程的控制三个核⼼组件

// Promise 对象
// 由编译器在协程帧内创建的对象，它是协程的⼤脑，控制着协程的⾏为，Promise 类型必须提供以下核⼼接⼝，⽤来控制协程的⾏为
// 以下函数不是编译器“内置好的函数实现”，而是 promise_type 上的一个自定义点（customization point）。编译器只负责在固定时机调用它；具体返回什么 awaiter、是否挂起，由 promise_type 的作者决定

// get_return_object()
// 作⽤：创建并返回给调⽤者协程的返回值。这是在协程函数体执⾏之前被调⽤的。
// 返回值类型：协程的返回类型（例如外层的  Task、Generator ）
// 通常会⽤  coroutine_handle<Promise>::from_promise(*this)  来创建⼀
// 个指向当前Promise 对象的句柄，并⽤这个句柄来构造外层的返回值对象
 
// initial_suspend()
// 作⽤：决定协程在开始执⾏函数体之前是否应该先挂起。
// 返回值：⼀个满⾜  Awaitable  概念的对象（通常是  std::suspend_always  或std::suspend_never ）。
//
// std::suspend_always{} : 总是挂起。这意味着协程⼀创建就是惰性的，不会⾃动开始执⾏，需要⼿动  resume(), 这是“懒汉式”协程的常⻅选择。
// std::suspend_never{} : 从不挂起。协程创建后会⽴即开始执⾏，直到遇到第⼀个挂起点。这是“饿汉式”协程的常⻅选择

// final_suspend()
// 作⽤：决定协程在执⾏完函数体（或通过  co_return  返回）后，在彻底销毁⾃⾝之前是否应该挂起。
// 返回值：同样是⼀个  Awaitable 概念对象。（通常是  std::suspend_always  或std::suspend_never ）。
// 
// 重要提⽰：如果返回  std::suspend_always ，你必须在协程外部某处⼿动调⽤ .destroy()  来销毁协程帧，否则会发⽣内存泄漏。
// 如果返回  std::suspend_never ，协程会在返回后⾃动清理⾃⼰。
// 主要用于使⽤返回 std::suspend_always ，在  final_suspend()  中挂起，可以让
// 你在协程外部有机会在其销毁前读取最终状态或结果

// return_void()  和  return_value(...)  
// 作⽤：处理  co_return  语句。
// Promise 类型 必须实现这两个的其中之⼀，但不能同时实现。
// void return_void() : ⽤于处理  co_return; （⽆返回值）。
// void return_value(type value) : ⽤于处理  co_return value; （有返回值）。value  的类型由你指定，通常你会把它存储到  Promise  的⼀个成员变量中，以便外部获取。

// yield_value(...)
// 作⽤：处理  co_yield  语句。 co_yield expression 本质上被编译器翻译为co_await promise.yield_value(expression) 。
// 返回值：⼀个  Awaitable  概念对象，⽤于决定在产出值之后是否要挂起协程（通常返回std::suspend_always{}  来挂起，让调⽤者有机会处理产出的值）
// 主要用于接收产出的值，将其存储到 Promise 类型 的⼀个成员变量中，然后返回⼀个挂起指⽰器。

// unhandled_exception()
// 作⽤：当协程体内发⽣异常，并且该异常未被协程体内的  try / catch  块捕获时，这个异常会被⾃动传递给  unhandled_exception()  ⽅法。
// unhandled_exception() : Promise 类型的核⼼异常处理函数，协程内任何未捕获的异常都会调⽤此函数，
// std::current_exception() : 捕获当前异常并转换为 std::exception_ptr，
// std::rethrow_exception() : 重新抛出存储的异常。
// 
// RAII 模式在协程中依然有效，即使协程抛出异常，栈上的对象也会正确析构，协程帧本⾝的内存由  coroutine_handle  管理

// await_transform()
// await_transform  是  Promise 类型的⼀个可选成员函数，它允许在  co_await  表达式上应⽤⾃定义转换。
// 当编译器遇到  co_await expression 时，会查找  Promise 类型的 await_transform(type expression)  ⽅法，找不到就编译报错，
// 本质上就是⽀持把⼀个 expression 变成Awaitable对象。
// 
// 返回值：⼀个  Awaitable  概念对象


// 协程句柄 
// 协程句柄是⼀个⾮拥有的、轻量级的句柄，它代表并允许你从外部直接操作⼀个特定的协程帧，
// 它是你与协程运⾏时交互的主要接⼝，你可以把它想象成⼀个指向特定协程的遥控器，
// 有点类似于系统API的线程句柄，⽂件句柄，或者理解成类似指向 Promise 对象的智能指针，
// 但是功能跟智能指针就不搭边了，智能指针的核⼼是要控制资源的释放，这⾥是要管理 Promise 对象。

// 在协程返回类型中定义  std::coroutine_handle<Promise> handle 的句柄成员变量


// Awaitable 对象 
// 在 C++20 协程中，任何可以出现在  co_await  表达式右边的对象，都是⼀个 Awaitable 对象。
// 它的核⼼作⽤是：定义当协程执⾏到  co_await expression 的⾏为，具体来说它控制三个⽅⾯的问题：
// 是否需要暂停当前协程？
// 在暂停之后、恢复之前，需要安排什么异步操作？
// 在恢复之后，如何获取异步操作的结果

// ⼀个类型要成为 Awaitable，它必须实现三个特定的成员函数await_ready / await_suspend / await_resume, 
// 或者通过 operator co_await 重载返回⼀个实现了这些函数的对象


//// 增强的可等待对象，添加更多日志
//struct AsyncOperation {
//    int value;
//    bool ready = false;
//    const char* name;
//
//    AsyncOperation(int v, bool r, const char* n = "")
//        : value(v), ready(r), name(n) {
//        std::cout << "[" << name << "] AsyncOperation 构造: value=" << value << ", ready=" << ready << " (线程: " << std::this_thread::get_id() << ")" << std::endl;
//    }
//
//    bool await_ready() const noexcept {
//        std::cout << "[" << name << "] await_ready() 调用, 返回: " << ready << " (线程: " << std::this_thread::get_id() << ")" << std::endl;
//        return ready;
//    }
//
//    void await_suspend(std::coroutine_handle<> handle) noexcept {
//        std::cout << "[" << name << "] await_suspend() 调用, 协程句柄: " << handle.address() << " (线程: " << std::this_thread::get_id() << ")" << std::endl;
//
//        std::cout << "[" << name << "] await_suspend() 返回, 协程即将挂起" << " (线程: " << std::this_thread::get_id() << ")" << std::endl;
//    }
//
//    int await_resume() noexcept {
//        std::cout << "[" << name << "] await_resume() 调用, 返回结果: " << value << " (线程: " << std::this_thread::get_id() << ")" << std::endl;
//        return value;
//    }
//};
//
//struct Task {
//    struct promise_type {
//        Task get_return_object() {
//            std::cout << "promise_type::get_return_object() 调用" << std::endl;
//            return Task{ std::coroutine_handle<promise_type>::from_promise(*this) };
//        }
//
//        std::suspend_never initial_suspend() noexcept {
//            std::cout << "promise_type::initial_suspend() 调用 - 立即开始执行" << std::endl;
//            return {};
//        }
//
//        std::suspend_always final_suspend() noexcept {
//            std::cout << "promise_type::final_suspend() 调用 - 协程结束" << std::endl;
//            return {};
//        }
//
//        void unhandled_exception() {
//            std::cout << "promise_type::unhandled_exception() 调用" << std::endl;
//        }
//
//        void return_void() {
//            std::cout << "promise_type::return_void() 调用 - 协程正常返回" << std::endl;
//        }
//    };
//
//    std::coroutine_handle<promise_type> handle;
//
//    Task(std::coroutine_handle<promise_type> h) : handle(h) {
//        std::cout << "Task 对象构造, 句柄: " << handle.address() << std::endl;
//    }
//
//    ~Task() {
//        if (handle) {
//            std::cout << "Task 析构, 销毁协程句柄" << std::endl;
//            handle.destroy();
//        }
//    }
//};
//
//Task detailed_async_example() {
//    std::cout << "=== 协程函数开始执行 ===" << " (线程: " << std::this_thread::get_id() << ")" << std::endl;
//
//    std::cout << "\n--- 第一次 co_await ---" << " (线程: " << std::this_thread::get_id() << ")" << std::endl;
//    int result1 = co_await AsyncOperation{ 100, false, "操作1" };
//    std::cout << "第一次 co_await 后继续执行, 结果: " << result1 << " (线程: " << std::this_thread::get_id() << ")" << std::endl;
//
//    std::cout << "\n=== 协程函数执行完成 ===" << " (线程: " << std::this_thread::get_id() << ")" << std::endl;
//}
//
//int main() {
//    std::cout << "主函数开始 (线程: " << std::this_thread::get_id() << ")" << std::endl;
//
//    {
//        std::cout << "\n********** 创建协程任务 **********" << " (线程: " << std::this_thread::get_id() << ")" << std::endl;
//        auto task = detailed_async_example();
//        std::cout << "协程任务已创建，控制权返回主函数,恢复协程的执行" << " (线程: " << std::this_thread::get_id() << ")" << std::endl;
//
//        task.handle.resume();
//
//        // 给异步操作时间完成
//        std::cout << "\n主线程等待 3 秒..." << " (线程: " << std::this_thread::get_id() << ")" << std::endl;
//        std::this_thread::sleep_for(std::chrono::seconds(3));
//        std::cout << "主线程待结束" << " (线程: " << std::this_thread::get_id() << ")" << std::endl;
//    } // task 析构
//
//    std::cout << "\n主函数结束" << " (线程: " << std::this_thread::get_id() << ")" << std::endl;
//
//    return 0;
//}


// 异步线程恢复的co_wait
//// 增强的可等待对象，添加更多日志
//struct AsyncOperation {
//    int value;
//    bool ready = false;
//    const char* name;
//
//    AsyncOperation(int v, bool r, const char* n = "")
//        : value(v), ready(r), name(n) {
//        std::cout << "[" << name << "] AsyncOperation 构造: value=" << value << ", ready=" << ready << " (线程: " << std::this_thread::get_id() << ")" << std::endl;
//    }
//
//    bool await_ready() const noexcept {
//        std::cout << "[" << name << "] await_ready() 调用, 返回: " << ready << " (线程: " << std::this_thread::get_id() << ")" << std::endl;
//        return ready;
//    }
//
//    void await_suspend(std::coroutine_handle<> handle) noexcept {
//        std::cout << "[" << name << "] await_suspend() 调用, 协程句柄: " << handle.address() << " (线程: " << std::this_thread::get_id() << ")" << std::endl;
//
//        // 启动异步操作
//        std::thread([this, handle, name = this->name]() {
//            std::cout << "[" << name << "] 异步线程开始 (线程: " << std::this_thread::get_id() << ")" << std::endl;
//
//            std::this_thread::sleep_for(std::chrono::seconds(1));
//            this->ready = true;
//
//            std::cout << "[" << name << "] 异步操作完成, 准备恢复协程" << " (线程: " << std::this_thread::get_id() << ")" << std::endl;
//
//            // 恢复协程执行
//            handle.resume();
//
//            std::cout << "[" << name << "] 异步线程结束" << " (线程: " << std::this_thread::get_id() << ")" << std::endl;
//        }).detach();
//
//        std::cout << "[" << name << "] await_suspend() 返回, 协程即将挂起" << " (线程: " << std::this_thread::get_id() << ")" << std::endl;
//    }
//
//    int await_resume() noexcept {
//        std::cout << "[" << name << "] await_resume() 调用, 返回结果: " << value << " (线程: " << std::this_thread::get_id() << ")" << std::endl;
//        return value;
//    }
//};
//
//struct Task {
//    struct promise_type {
//        int current_value;
//
//        Task get_return_object() {
//            std::cout << "promise_type::get_return_object() 调用" << std::endl;
//            return Task{ std::coroutine_handle<promise_type>::from_promise(*this) };
//        }
//
//        std::suspend_never initial_suspend() noexcept {
//            std::cout << "promise_type::initial_suspend() 调用 - 立即开始执行" << std::endl;
//            return {};
//        }
//
//        std::suspend_always final_suspend() noexcept {
//            std::cout << "promise_type::final_suspend() 调用 - 协程结束" << std::endl;
//            return {};
//        }
//
//        void unhandled_exception() {
//            std::cout << "promise_type::unhandled_exception() 调用" << std::endl;
//        }
//
//        void return_void() {
//            std::cout << "promise_type::return_void() 调用 - 协程正常返回" << std::endl;
//        }
//    };
//
//    std::coroutine_handle<promise_type> handle;
//
//    Task(std::coroutine_handle<promise_type> h) : handle(h) {
//        std::cout << "Task 对象构造, 句柄: " << handle.address() << std::endl;
//    }
//
//    ~Task() {
//        if (handle) {
//            std::cout << "Task 析构, 销毁协程句柄" << std::endl;
//            handle.destroy();
//        }
//    }
//};
//
//Task detailed_async_example() {
//    std::cout << "=== 协程函数开始执行 ===" << " (线程: " << std::this_thread::get_id() << ")" << std::endl;
//
//    std::cout << "\n--- 第一次 co_await ---" << " (线程: " << std::this_thread::get_id() << ")" << std::endl;
//    int result1 = co_await AsyncOperation{ 100, false, "操作1" };
//    std::cout << "第一次 co_await 后继续执行, 结果: " << result1 << " (线程: " << std::this_thread::get_id() << ")" << std::endl;
//
//    std::cout << "\n--- 第二次 co_await ---" << " (线程: " << std::this_thread::get_id() << ")" << std::endl;
//    int result2 = co_await AsyncOperation{ 200, false, "操作2" };
//    std::cout << "第二次 co_await 后继续执行, 结果: " << result2 << " (线程: " << std::this_thread::get_id() << ")" << std::endl;
//
//    std::cout << "\n--- 第三次 co_await (就绪状态) ---" << " (线程: " << std::this_thread::get_id() << ")" << std::endl;
//    int result3 = co_await AsyncOperation{ 300, true, "操作3" };
//    std::cout << "第三次 co_await 后继续执行, 结果: " << result3 << " (线程: " << std::this_thread::get_id() << ")" << std::endl;
//
//    std::cout << "\n=== 协程函数执行完成 ===" << " (线程: " << std::this_thread::get_id() << ")" << std::endl;
//}
//
//int main() {
//    std::cout << "主函数开始 (线程: " << std::this_thread::get_id() << ")" << std::endl;
//
//    {
//        std::cout << "\n********** 创建协程任务 **********" << " (线程: " << std::this_thread::get_id() << ")" << std::endl;
//        auto task = detailed_async_example();
//        std::cout << "协程任务已创建，控制权返回主函数" << " (线程: " << std::this_thread::get_id() << ")" << std::endl;
//
//        // 给异步操作时间完成
//        std::cout << "\n主线程等待 3 秒..." << " (线程: " << std::this_thread::get_id() << ")" << std::endl;
//        std::this_thread::sleep_for(std::chrono::seconds(3));
//        std::cout << "主线程等待结束" << " (线程: " << std::this_thread::get_id() << ")" << std::endl;
//    } // task 析构
//
//    std::cout << "\n主函数结束" << " (线程: " << std::this_thread::get_id() << ")" << std::endl;
//
//    return 0;
//}