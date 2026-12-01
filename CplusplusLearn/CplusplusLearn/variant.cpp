#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <tuple>
#include <array>
#include <variant>
#include <type_traits>
#include <iomanip>

using namespace std;

// std::variant  是 C++17 标准库中加⼊的⼀个类模板，它代表⼀个类型安全的联合体（union）。它可以持有其模板参数列表中指定的任何⼀种类型的值
// 传统的联合体（union）不是类型安全的。你需要⾃⼰记住当前存储的是哪种类型，
// 如果访问错了（⽐如在⼀个存储int的union上读取float），会导致未定义⾏为，⽽且它⽆法处理⾮平凡类型（如  std::string ）

// 定义和赋值修改
//int main()
//{
//	// 定义⼀个 variant，它可以存储⼀个 int, ⼀个 double, 或⼀个 std::string
//	variant<int, double, std::string> v;
//
//	v = 42;
//	cout << "int: " << std::get<int>(v) << endl;
//
//	v = 3.14;
//	cout << "double: " << std::get<double>(v) << endl;
//
//	v = "hello";
//	cout << "string: " << std::get<string>(v) << endl;
//
//	// 赋值时如果找不到对应类型的值则报错
//	// v = std::pair<int, int>{}; // Error
//
//	// 使⽤index()获取当前持有的类型索引
//	cout << "Current index: " << v.index() << endl;
//
//	variant<string, string> v2;
//	// v2 = "abc"; // Error
//
//	return 0;
//}

// 访问值
// 使⽤ std::get<Type> 或 std::get<index>
// 可以通过类型或索引来直接获取值。但如果当前variant存储的不是你请求的类型/索引，它会抛出std::bad_variant_access异常
//int main()
//{
//	variant<int, double> v = 42;
//	try {
//		std::cout << std::get<int>(v) << std::endl;
//		std::cout << std::get<0>(v) << std::endl;
//		std::cout << std::get<double>(v) << std::endl; // 抛出异常
//	} 
//	catch(const std::bad_variant_access & e) {
//		std::cout << "Error: " << e.what() << std::endl;
//	}
//
//	return 0;
//}
// 
// 使⽤ std::get_if<Type> 
// std::get_if不会抛出异常。它接受⼀个指针参数，如果variant当前存储的是指定类型，则返回⼀个指向该值的指针；否则返回nullptr
//int main()
//{
//	variant<int, double, string> v = "hello";
//
//	// 使⽤std::get_if尝试获取值
//	if (auto pval = get_if<int>(&v))
//		cout << "int value: " << *pval << endl;
//	else if (auto pval = std::get_if<double>(&v)) 
//		std::cout << "double value: " << *pval << std::endl;
//	else if (auto pval = std::get_if<std::string>(&v))
//		std::cout << "string value: " << *pval << std::endl;
//	
//	return 0;
//}
//
// 使⽤ std::visit（推荐，最安全强⼤）
// std::visit  允许你提供⼀个“访问者”（visitor）来根据当前存储的类型执⾏相应的操作，
// 这是最类型安全、最清晰的⽅式。第⼀个参数访问者是⼀个可调⽤对象，通常是⼀个重载了operator()的类（或者使⽤lambda表达式结合overloaded技巧）
// std::visit会把std::variant对象中存储的值取出来，作为参数传给visitor可调⽤处理
//
//using value_t = std::variant<int, double, std::string>;
//
//struct VisitorOP 
//{
//	void operator()(int i) const
//	{
//		cout << "double: " << i << endl;
//	}
//
//	void operator()(double d) const
//	{
//		std::cout << "double: " << d << '\n';
//	} 
//	
//	void operator()(const std::string& s) const {
//		std::cout << "string: " << s << '\n';
//	}
//};
//
//template<class... Ts>
//struct overloaded :Ts...{using Ts::operator()...;};
//
//template<class... Ts>
//overloaded(Ts...) -> overloaded<Ts...>;
//
//int main()
//{
//	vector<value_t> vec = { 10,1.5,"hello" };
//
//	for (auto& v : vec)
//	{
//		visit(VisitorOP(), v);
//	}
//	cout << endl;
//
//	for (auto& v : vec)
//	{
//		// 1. void visitor, only called for side - effects(here, for I / O)
//		visit([](auto&& arg) { cout << arg;}, v);
//
//		// 2. value-returning visitor, demonstrates the idiom of returning another variant
//		value_t w = visit([](auto&& arg)->value_t {return arg + arg;}, v);
//	
//		// 3. type-matching visitor: a lambda that handles each type differently
//		std::cout << ". After doubling, variant holds ";
//		std::visit([](auto&& arg)
//			{
//				using T = std::decay_t<decltype(arg)>;
//				if constexpr (std::is_same_v<T, int>)
//					std::cout << "int with value " << arg << '\n';
//				else if constexpr (std::is_same_v<T, double>)
//					std::cout << "double with value " << arg << '\n';
//				else if constexpr (std::is_same_v<T, std::string>)
//					std::cout << "std::string with value " << std::quoted(arg)
//					<< '\n';
//				else
//					static_assert(false, "non-exhaustive visitor!");
//			}, w);
//	}
//
//	std::cout << '\n';
//
//	for (auto& v : vec)
//	{
//		// 4. another type-matching visitor: a class with 3 overloaded
//		std::visit(overloaded{
//			[](int arg) { std::cout << arg << ' '; },
//			[](double arg) { std::cout << arg << ' '; },
//			[](const std::string& arg) { std::cout << arg << ' '; }
//			}, v);
//	}
//
//	return 0;
//}