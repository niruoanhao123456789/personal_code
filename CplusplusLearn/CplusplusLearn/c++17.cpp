#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <tuple>
#include <array>
#include <optional>
using namespace std;

// 结构化绑定是⼀个语法糖，它允许你从⼀个数组、结构体、元组或类似的拥有多个数据成员的对象中，⼀次性声明并初始化多个变量
// 结构化绑定的变量数量必须与表达式中的元素数量匹配
// 结构化绑定的变量⽣命周期与绑定的对象相同
// 结构化绑定的变量是表达式中对应元素的副本或引⽤
// 结构化绑定不能⽤于类的私有成员，除⾮在类的成员函数内部
// 结构化绑定不⽀持嵌套绑定
//
//int main()
//{
//	// 解包数组
//	int arr[2] = { 1,2 };
//	auto [x, y] = arr;
//	cout << "x: " << " y: " << y << endl;
//
//	// 需要注意的是结构化绑定是将arr中的值拷⻉给x和y
//	// 也就是说x和y的改变，不影响数组中的值
//
//	x++;
//	cout << arr[0] << endl;
//
//	// 这⾥加引⽤，就可以做到xx和yy是数组中对应值的别名
//	auto& [xx, yy] = arr;
//	xx++;
//	cout << arr[0] << endl;
//
//	// 解包元组(std::tuple)
//	std::tuple<int, double, std::string> t(1, 2.3, "hello");
//	auto [a1, b1, c1] = t;
//	auto& [a2, b2, c2] = t;
//	auto&& [a3, b3, c3] = move(t);
//	// auto& [a4, b4] = std::make_tuple(1, 2); // 编译报错
//	auto&& [a5, b5] = std::make_tuple(1, 2); // 这里是右值
//	
//	// 解包结构体/类
//	struct Point 
//	{
//		void func()
//		{
//			auto [x1, y1] = *this;
//			cout << x1 << endl;
//			cout << y1 << endl;
//		}
//
//		double x, y;
//	};
//
//	// 如果成员变量是私有的，则⽆法做结构化绑定
//	Point p{ 1.1, 2.2 };
//	auto [x1, y1] = p; // x1=1.1, y1=2.2
//	cout << x1 << endl;
//	cout << y1 << endl;
//
//	// 结构化绑定不⽀持嵌套绑定
//	// auto [[mm1, mm2], nn1] = std::make_tuple(p, 1); // 报错
//	auto [m1, n1] = std::make_tuple(p, 1);
//
//	// 实践使⽤场景：范围for叠加结构化绑定使⽤遍历map
//	std::unordered_map<std::string, int> m = { { "xxxx", 1 },{ "yyyy", 2 } };
//	for (const auto& [key, value] : m)
//	{
//		std::cout << key << ": " << value << "\n";
//	}
//
//	return 0;
//}


// inline 变量
// C++17 中引⼊的 inline 变量， 解决 ODR（One Definition Rule，单定义规则） 使⽤问题
// 
// .h 定义全局变量，多个 .cpp 包含就会被定义多次，会报链接错误。 
// const和static  全局变量默认有内部链接（Internal Linkage，不会报链接错误，
// 但是意味着每个包含.h  的.cpp  ⽂件（翻译单元）都会⾃⼰创建⼀个独⽴的  bufferSize和cacheSize   变量。
// 虽然这些变量名字和值都⼀样，但它们的地址是不同的。这违背了“全局唯⼀常量”的初衷
// 在inline变量引入之前，要⼀个真正的、所有翻译单元共享的全局变量，你必须在头⽂件中⽤  extern  声明，再在某⼀个.cpp⽂件中单独定义
// 
// 
// inline  关键字⽤于变量时，其主要含义是：允许（甚⾄要求）在多个翻译单元中定义相同的变量，并且保证这些定义指向的是同⼀个实体（同⼀个地址）

// 在多个翻译单元(.cpp⽂件)中包含此头⽂件会导致链接错误
// inline int bufferSize = 1024; // 不会链接报错
//const int bufferSize = 1024; // 每个.cpp⽂件都会有⾃⼰的`bufferSize`副本，这不是我们想要的
//inline const int cacheSize = 4 * 1024; // 每个.cpp⽂件都是同⼀个cacheSize

// 类的静态成员变量的定义初始化
// C++17之前，类的静态成员变量，要做声明和定义分离
// C++17之后，使⽤  inline ，你可以在声明的同时直接初始化
// C++17前:
//// Cache.h
//class Widget {
//public:
//	static std::string name; // 声明
//	static const int version = 1; // 仅对整型static const允许类内定义初始化
//};
//// Cache.cpp
//std::string Widget::name = "张三"; // 定义初始化
//
// C++17之后
//// Cache.h
//class Widget {
//public:
//	inline static std::string name = "张三"; // 定义初始化
//	static const int version = 1; // 仅对整型static const允许类内定义初始化
//};

// C++17 允许在 if 和 switch 语句中声明并初始化变量
// ⽰例1: if语句中的初始化
//void ifWithInit() {
//	std::unordered_map<std::string, int> m = { { "Alice", 25 },{ "Bob", 30 } };
//	// 在if条件中初始化变量
//	if (auto it = m.find("Alice"); it != m.end()) {
//		std::cout << "Found Alice, age: " << it->second << std::endl;
//	} 
//	else{
//		std::cout << "Alice not found" << std::endl;
//	} 
//	// 变量it的作⽤域仅限于if - else块
//}
//
//int checkValue(int v) {
//		return v % 2;
//	} 
//
//// ⽰例2: switch语句中的初始化
//void switchWithInit(int value) 
//{
//	// 在switch条件中初始化变量
//	switch (auto status = checkValue(value); status)
//	{
//	case 0:
//		std::cout << "Status is zero" << std::endl;
//		break;
//	case 1:
//		std::cout << "Status is one" << std::endl;
//		break;
//	default:
//		std::cout << "Unknown status: " << status << std::endl;
//	}
//	// status的作⽤域仅限于switch块
//
//} 
//
//int main()
//{
//	ifWithInit();
//	switchWithInit(42);
//	return 0;
//}


// 拷⻉省略（Copy Elision）是编译器的⼀种优化技术，⽬的是避免创建不必要的临时对象，从⽽提升性能。
// 最常⻅的拷⻉省略形式就是 返回值优化（ unnamed return value optimization,URVO） 和 命名返回值优化（Named Return Value Optimization, NRVO）
// 在学习类与对象时有奖


// if constexpr
// if constexpr是 C++17 引⼊的⼀种条件编译语句，它允许在编译时根据常量表达式的结果决定编译哪部分代码，未选择的分⽀代码不会编译成指令，直接丢弃
// 
// 与普通 if 的区别 ：
// if constexpr
// 在编译期求值，要求条件时常量表达式，在分支上只匹配分支代码，可以依赖模板参数
//
// if
// 在运行时求值，可以是任意表达式，生成所有分支代码，在模板中使用有限制
//
//// 基本用法
//template<typename T>
//auto printTypeInfo(const T& value)
//{
//	if constexpr (std::is_integral_v<T>)
//	{
//		cout<<value << " is an integral type" << std::endl;
//	}
//	else if constexpr (std::is_floating_point_v<T>) {
//		std::cout << value << " is a floating point type" << std::endl;
//	} 
//	else if constexpr (std::is_pointer_v<T>) {
//		std::cout << "Pointer to " << *value << std::endl;
//	} 
//	else{
//		std::cout << value << " is some other type" << std::endl;
//	}
//}
//
//// 在模板元编程中使用
//template<typename T,typename... Args>
//void printArgs(T&& arg, Args&&... args)
//{
//	cout << arg;
//
//	if constexpr (sizeof ...(args) > 0)
//	{
//		cout << ", ";
//		printArgs(forward<Args>(args)...);
//	}
//	else
//		cout << std::endl;
//}
//
//// 类型分发
//template<typename T>
//void process(T value)
//{
//	if constexpr (is_same_v<T, int>)
//	{
//		std::cout << "Processing int: " << value * 2 << std::endl;
//	}
//	else if constexpr (std::is_same_v<T, std::string>) {
//		std::cout << "Processing string: " << value.length() << " chars" <<
//			std::endl;
//	} 
//	else{
//		static_assert(std::is_same_v<T, int> || std::is_same_v<T, std::string>,
//		"Unsupported type");
//	}
//}
//
//int main() {
//	printTypeInfo(42);
//	printTypeInfo(3.14);
//	int x = 10;
//	printTypeInfo(&x);
//	printTypeInfo("hello");
//	printArgs(1, 2.5, "three", '4');
//	process(100);
//	process(std::string("test"));
//	//process(3.14); // 编译错误，因为static_assert
//
//	return 0;
//}


// 折叠表达式
//  C++17 之前，当我们编写可变参数模板（Variadic Templates）时，通常需要使⽤递归来展开参数包
//template<typename T>
//T sum(T t)
//{
//	return t;
//}
//
//template<typename T, typename... Args>
//T sum(T first, Args... args)
//{
//	return first + sum(args...); // 递归调用
//}
//
//void ShowList()
//{
//	cout << endl;
//}
//
//template<class T,class ...Args>
//void ShowList(T x, Args... args)
//{
//	// args是N个参数的参数包
//	// 调⽤ShowList，参数包的第⼀个传给x，剩下N-1传给第⼆个参数包
//	cout << x << " ";
//	ShowList(args...);
//}
//
//// 编译时递归推导解析参数
//template<class ...Args>
//void Print(Args... args)
//{
//	ShowList(args...);
//}
//
//int main()
//{
//	cout << sum(1, 2, 3, 4, 5) << endl;
//	Print(1, string("xxxxx"), 3.14);
//
//	return 0;
//}
//
// 折叠表达式则能有效解决这个问题，其允许使⽤简洁的语法直接对参数包中的所有参数进⾏⼆元操作符的“折叠”计算
//template<typename... Args>
//bool all(Args... args)
//{
//	return (... &&  args);
//	// return ((true && true) && true) && false;
//}
//
//template<typename... Args>
//auto sum(Args... args)
//{
//	return (args + ...);
//	// 等价于 return (arg1 + (arg2 + (arg3 + ...)));
//}
//
//int main()
//{
//	cout << all() << endl;
//	// cout << sum() << endl; // 编译报错
//
//	return 0;
//}

// 具体语法
// ⼀元右折叠(pack op ...)
// 展开形式：(pack1 op(pack2 op(pack3 op ... (packN - 1 op packN))))
// 计算顺序：从右向左

// ⼀元左折叠(... op pack)
// 展开形式：((((pack1 op pack2) op pack3) op ...) op packN)
// 计算顺序：从左向右
// 
// 带初始值的⼆元右折叠(pack op ... op init)
// 展开形式：(pack1 op(pack2 op(pack3 op ... (packN op init))))
// 计算顺序：从右向左

// 带初始值的⼆元左折叠(init op ... op pack)
// 展开形式：((((init op pack1) op pack2) op ...) op packN)
// 计算顺序：从左向右


// 一元左折叠
//template<typename... Args>
//bool all(Args... args)
//{
//	return (... && args);
//}
//
//// 一元右折叠
//template<typename... Args>
//auto sum(Args... args)
//{
//	return (args + ...);
//}
//
//int main()
//{
//	cout << all(true, true, true, false) << endl;
//	cout << sum(1, 2, 3, 4);
//
//	return 0;
//}

// 二元左折叠
//template<typename... Strings>
//string concat_left(Strings... strs)
//{
//	return (string("%%") + ... + strs);
//}
//
//// 二元右折叠，初始值为空字符串
//template<typename... Strings>
//string concat_right(Strings... strs)
//{
//	return (strs + ... + string("%%"));
//}
//
//// ⼆元左折叠
//template<typename... Args>
//void print(Args&&... args) {
//	(std::cout << ... << args) << '\n';
//	// 等价于 (((std::cout << arg1) << arg2) << ...) << argN;
//} 
//
//// ⼀个更⾼级的技巧：使⽤逗号运算符和lambda来添加分隔符
//template<typename... Args>
//void print_with_separator(Args&&... args) {
//	auto print_elem = [](const auto& x) {
//		std::cout << x << " ";
//		};
//	(..., print_elem(args)); // ⼀元左折叠：
//	// ((print_elem(arg1),print_elem(arg2)), print_elem(arg3))
//	std::cout << std::endl;
//} 
//
//template<typename T, typename... Args>
//void push_back_vec(std::vector<T>& v, Args&&... args)
//{
//	(v.push_back(std::forward<Args>(args)), ...);
//}
//
//int main() {
//	std::cout << concat_left("x", "y", "z") << "\n";
//	std::cout << concat_right("x", "y", "z") << "\n";
//	print(1, "hello", 3.14); // 输出 "1hello3.14"
//	print_with_separator(1, "hello", 3.14); // 输出 "1 hello 3.14"
//	std::vector<int> v;
//	push_back_vec(v, 1, 2, 3, 4);
//	for (int i : v)
//		std::cout << i << ' ';
//	std::cout << '\n';
//
//	return 0;
//}


// 当参数包为空时，折叠表达式的⾏为取决于操作符和是否有初始值：
 //对于⼀元折叠（没有初始值）：
 //如果对空包使⽤&& ，其值为  true 。
 //如果对空包使⽤ || ，其值为  false 。
 //如果对空包使⽤, ，其值为  void() 。
 //对其他所有操作符使⽤⼀元折叠会导致编译错误。

 //对于⼆元折叠（有初始值）：
 //如果参数包为空，表达式的结果就是初始值  init

//template<typename... Args>
//bool all(Args... args)
//{
//	return (...&&ags);
//}
//
//template<typename... Args>
//auto sum(Args... args)
//{
//	return (args + ...);
//}
//
//int main()
//{
//	cout << all() << endl;
//	cout << sum() << endl;
//
//	return 0;
//}

// 类模板参数⾃动推导
// C++17 引⼊了类模板参数⾃动推导，其允许编译器根据构造函数的参数⾃动推导模板参数类型，从⽽简化类模板的实例化
//
//int main()
//{
//	// C++17之前需要指定模板参数
//	vector<int> v1 = { 1,2,3 };
//
//	// C++17可以自动推导
//	vector v2 = { 4,5,6 };		  // 推导为vector<int>
//	vector v3{ "hello","world" }; // 推导为vector<const char*>
//
//	vector v4(10, 1);
//	vector v5(v1.begin(), v1.end());
//
//	// vector v6; // 报错
//
//	std::cout << typeid(v2).name() << std::endl;
//	std::cout << typeid(v3).name() << std::endl;
//	std::cout << typeid(v4).name() << std::endl;
//	std::cout << typeid(v5).name() << std::endl;
//
//	// 类似地适⽤于其他容器
//	std::array a = { 1, 2, 3 }; // 推导为array<int, 3>
//	std::pair p(1, 2.0); // 推导为pair<int, double>
//	std::tuple t(1, 2.0, "three"); // 推导为tuple<int, double, const char*>
//	std::cout << "v2 size: " << v2.size() << std::endl;
//	std::cout << "a size: " << a.size() << std::endl;
//	std::cout << "p first: " << p.first << ", second: " << p.second << std::endl;
//
//	return 0;
//}

// 非类型模板参数
// ⾮类型模板参数是⼀个具有特定类型的常量值
// C++17 之前，⾮类型模板参数的类型必须被明确指定
// C++17 允许我们使⽤  auto  关键字作为⾮类型模板参数的占位符，编译器会根据实例化时提供的实参⾃动推导出该参数的类型
// 在 C++20 之前，⾮类型模板参数的类型被严格限制在：整型/枚举类型/指针类型/左值引⽤ / std::nullptr_t
// ++20 打破了这⼀限制，允许浮点数，允许你使⽤满⾜特定条件的类类型（称为“字⾯量类类型”）的对象作为编译期常量，并传递给模板
//
//template<auto Value>
//void printValue()
//{
//	cout << "Type: " << typeid(Value).name() << endl;
//}
//
//// ⼀个简单的字⾯量类类型
//struct Point
//{
//	int x;
//	int y;
//};
//
//template<auto... Value>
//struct ValueList
//{
//	ValueList()
//	{
//		((cout << Value << " "), ...);
//	}
//}; // ⼀个编译期的值列表
//
//const char arr[] = "hello";
//int main()
//{
//	printValue<42>(); // auto 被推导为 int
//	printValue<3.14>(); // auto 被推导为 double C++20开始才⽀持
//	printValue<'A'>(); // auto 被推导为 char
//	printValue<true>(); // auto 被推导为 bool
//	printValue<nullptr>(); // auto 被推导为 nullptr_t
//	// printValue<"hello">(); // 错误：字符串字⾯量不能作为⾮类型模板参数
//	printValue<arr>(); // auto 被推导为 const char*
//
//	// C++20开始⽀持字⾯量类类型作为⾮类型模板参数
//	printValue < Point{ 10, 20 } > ();
//	constexpr std::array arr{ 1, 2, 3, 4, 5 };
//	printValue<arr>();
//	// 计算值列表中的值的类型
//	ValueList<1, 2.2, 'a'> vl;
//
//	return 0;
//}


// 嵌套命名空间
// C++17之前的嵌套命名空间
//namespace A {
//	namespace B {
//		namespace C {
//			void foo() {
//				std::cout << "Old nested namespace style" << std::endl;
//			}
//		}
//	}
//}
//
//// C++17的简洁嵌套命名空间
//namespace A::B::C
//{
//	void bar()
//	{
//		cout << "New nested namespace style" << std::endl;
//	}
//}
//
//namespace A::B
//{
//	void qux()
//	{
//		cout<< "Partially nested namespace" << std::endl;
//	}
//}
//
//int main()
//{
//	A::B::C::foo();
//	A::B::C::bar();
//	A::B::qux();
//
//	return 0;
//}


//  __has_include
// __has_include 是 C++17 引⼊的⼀个特殊预处理器功能，⽤于在编译时检查某个头⽂件是否可以被包含
// 主要⽬的是为了编写跨平台或跨编译器的可移植代码

//// ⽰例1: 检查标准库头⽂件
//#if __has_include(<optional>)
//	#include <optional>
//	#define HAS_OPTIONAL 1
//#else
//    #define HAS_OPTIONAL 0
//#endif
//
//// ⽰例2: 检查⾃定义头⽂件
//#if __has_include("my_header.h")
//#include "my_header.h"
//    #define HAS_MY_HEADER 1
//#else
//	#define HAS_MY_HEADER 0
//#endif
//
//// ⽰例3：检查是否⽀持⽂件系统相关库
//#if __has_include(<filesystem>)
//	#include <filesystem>
//	namespace fs = std::filesystem;
//#elif __has_include(<experimental / filesystem>)
//    #include <experimental/filesystem>
//    namespace fs = std::experimental::filesystem;
//#else
//    #error "需要 filesystem ⽀持"
//#endif
//
//int main() {
//	std::cout << "Optional support: " << HAS_OPTIONAL << std::endl;
//	std::cout << "My header support: " << HAS_MY_HEADER << std::endl;
//	// 实际使⽤
//#if HAS_OPTIONAL
//	std::optional<int> opt = 42;
//	std::cout << "Optional value: " << *opt << std::endl;
//#else
//	std::cout << "Optional not available" << std::endl;
//#endif
//
//	return 0;
//}


// 并⾏算法 
// 并⾏算法通过在现有标准库算法基础上添加执⾏策略(execution policy)参数来实现并⾏化。
// 这些策略告诉算法如何执⾏，C++17 定义了三种执⾏策略：
// a.顺序执⾏(sequenced_policy)
// 标识符 : std::execution::seq
// 保证执⾏是顺序的，如同没有指定策略⼀样
// 
// b.并⾏执⾏(parallel_policy)
// 标识符 : std::execution::par
// 允许算法以多线程并⾏执⾏
// 
// c.并⾏ + 向量化执⾏(parallel_unsequenced_policy)
// 标识符 : std::execution::par_unseq
// 允许并⾏化和向量化(如SIMD指令)
// 
// d.向量化执⾏(unsequenced_policy)
//  允许并⾏化和向量化(如SIMD指令)