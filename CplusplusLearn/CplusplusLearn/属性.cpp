#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <tuple>
#include <array>

using namespace std;

// 属性
// 属性是为代码实体（变量、函数、类等）添加额外信息的⼀种机制，这些信息可以帮助编译器进⾏优化、⽣成警告或错误，以及指导静态分析⼯具
// 在 C++11 之前，各编译器使⽤⾃⼰的语法，C++11将属性语法标准化引⼊了  [[ ]]  语法，但只提供了两个标准属性
// [[noreturn]]  (C++11)，指⽰函数不会返回到它的调⽤点，主要⽤于优化和错误检测。
// 通过明确告知编译器函数不会返回，编译器可以优化代码逻辑，例如跳过某些⽆效的后续代码执⾏等。
// 标记为 noreturn 的函数返回时，编译器会提⽰警告。
// [[carries_dependency]] （C++11)，⾼级并发属性，它是为专家级并发优化提供的⼯具
//
//#include <stdexcept>
//[[noreturn]] void fatal_error(const std::string& message) {
//	std::cerr << "Fatal error: " << message << std::endl;
//	std::exit(EXIT_FAILURE);
//	// 不需要 return 语句
//}
//
//// 2. 总是抛出异常的函数
//[[noreturn]] void throw_runtime_error(const char* message) {
//	throw std::runtime_error(message);
//	// 不会执⾏到这⾥
//}
//
//// 3. ⽆限循环的函数
//[[noreturn]] void event_loop() {
//	while (true) {
//		// 处理事件...
//	} 
//	// 不会执⾏到这⾥
//}
//
//// 编译器优化⽰例
//int main()
//{
//	fatal_error("error exit");
//
//	return 0;
//}

// [[deprecated]] (C++14) 
// ⽤于标记某个实体（如函数、类、变量、类型等）已被弃⽤，不建议再使⽤。
// 当编译器遇到使⽤被标记为  deprecated  的实体时，会发出编译警告
//
// 标记⼀个函数为弃⽤
//[[deprecated]]
//void old_function();
//
////  可以提供⼀条⾃定义的警告信息
//[[deprecated("Use the new_function() instead, which is safer and faster.")]]
//void legacy_function();
//
//// 也可以标记类、类型别名、变量等
//[[deprecated]]
//typedef char* CString;
//
//struct [[deprecated]] OldStruct{};
//
//[[deprecated]]
//int obsolete_variable;
//
//[[deprecated("This function is prone to errors. Use calculate() instead.")]]
//int compute() {
//	return 42;
//}
//
//// deprecated也可以⽤于类型、变量、枚举等
//// v1.0
//[[deprecated("这是v1.0版本，请使⽤v2.0改⽤connect(url, options)")]]
//void connect(std::string url)
//{
//}
//// v2.0
//void connect(std::string url, int options)
//{
//}
//
//int main() {
//	int x = compute(); // 编译时会产⽣警告或错误
//	std::cout << x << std::endl;
//	CString ptr = nullptr;
//	connect("https://en.cppreference.com/w/cpp/language/attributes.html");
//
//	return 0;
//}

// C++17
// [[fallthrough]]  (C++17)
// ⽤于在  switch  语句中显式地表明从⼀个  case  标签“贯穿”到下⼀个 case 标签是有意为之的，以避免编译器发出警告。
// [[nodiscard]] (C++17)
// ⽤于标记⼀个函数的返回值⾮常重要，调⽤者不应该忽略它。如果调⽤者没有使⽤返回值，编译器会发出警告。C++20 允许添加原因信息：[[nodiscard("xxx")]]
// [[maybe_unused]] (C++17)
// ⽤于抑制编译器对未使⽤实体发出的“未使⽤变量 / 参数”警告。

// [[fallthrough]] 属性
//void checkValue(int x)
//{
//	switch (x)
//	{
//	case 1:
//		std::cout << "Case 1" << std::endl;
//		[[fallthrough]]; // 故意不break，明确告知编译器
//	case 2:
//		std::cout << "Case 2" << std::endl;
//		break;
//	default:
//		std::cout << "Default case" << std::endl;
//	}
//}
//
//
//// [[nodiscard]] 属性
//[[nodiscard]] int computeSomethingImportant() {
//	return 42;
//}
//
//
//// [[maybe_unused]] 属性
//void someFunction([[maybe_unused]] int unusedParam) {
//	// 当你确实有意定义⼀个可能不会使⽤的变量（例如，
//	// 条件编译、为了清晰的代码结构、或者为了将来扩展）时，避免编译器产⽣烦⼈的警告
//	[[maybe_unused]] int unusedVar = 10;
//	// 不会产⽣未使⽤变量的警告
//}
//
//
//int main() {
//	checkValue(1);
//	// 忽略[[nodiscard]]结果的警告
//	computeSomethingImportant(); // 编译器可能会警告
//	// 正确的⽅式是使⽤返回值
//	int result = computeSomethingImportant();
//	std::cout << "Result: " << result << std::endl;
//	someFunction(100);
//	checkValue(1);
//
//	return 0;
//}

// [[likely]]  和  [[unlikely]]  (C++20)，这两个属性是⽤于向编译器提供分⽀预测的提⽰，
// 帮助编译器优化代码，使其在条件分⽀更可能或更不可能发⽣时，⽣成效率更⾼的机器代码
// 
// 现代 CPU 采⽤流⽔线技术，可以预先获取和解码后续的指令。当遇到条件分⽀（如  if  或
// switch ）时，CPU 必须猜测（预测）会⾛哪条路径以便提前加载指令。如果猜错了，就需要清
// 空流⽔线，重新加载正确的指令，这会带来显著的性能惩罚（称为分⽀预测错误惩罚）

// [[likely]] : 向编译器指⽰，它所在的代码路径（例如， if  语句的  true  分⽀，或 switch  语句的某个  case ）在程序执⾏过程中⾮常可能被采⽤。 
// [[unlikely]] : 向编译器指⽰，它所在的代码路径⾮常不可能被采⽤。准规定这些属性只是⼀个提⽰，编译器可以完全忽略它们。编译器可能会根据⾃⼰的分析结果覆盖你的提⽰

// 只有在你有充分的理由证明某个分⽀确实存在极端的概率偏差时，才使⽤这些属性，否则盲⽬使⽤可能会误导编译器，会适得其反，反⽽导致性能下降

//int process(int value) {
//	if (value > 0) [[likely]] {
//		// 这个分⽀在绝⼤多数情况下都会执⾏
//		return value * 2;
//	}
//	else [[unlikely]] {
//		// 错误处理路径，很少执⾏
//		//log_error("Invalid value");
//		return -1;
//	}
//}
//
//void func()
//{
//	int status = 0;
//	std::cin >> status;
//	// 也可以⽤于 switch 语句
//	switch (status) {
//	case 1: [[likely]]
//		//handle_success();
//		break;
//	case 2: [[unlikely]]
//		//handle_error();
//		break;
//	default: [[unlikely]]
//		// handle_unknown();
//		break;
//	}
//} 
//
//int main()
//{
//	process(1);
//	func();
//
//	return 0;
//}

// [[no_unique_address]]（C++20）⽤于优化类的内存布局。
// 它告诉编译器：被修饰的⾮静态数据空成员可能不需要在对象中拥有独⽴的地址空间，空成员就是无非静态成员变量的类对象
// 在 C++ 中，任何对象（即使是空类  class Empty {};  的对象）都必须拥有⼀个唯⼀的地址。
// 这意味着它的sizeof⾄少为 1（通常为 1），以确保在数组中，每个对象都能被区分开。
// 当你有⼀个类（ struct  或  class ）包含多个空类类型的成员时，每个空成员都会⾄少占⽤ 1 字节，再加上内存对⻬的填充字节，会导致⼤量内存浪费
// 空基类优化 (EBO - Empty Base Optimization)，C++ 标准允许编译器对空基类进⾏优化。如果⼀个类继承⾃空基类，编译器可以不为基类⼦对象分配任何空间，使其⼤⼩为零
// 要注意如果是相同类型的多个空成员，这个优化可能会失效