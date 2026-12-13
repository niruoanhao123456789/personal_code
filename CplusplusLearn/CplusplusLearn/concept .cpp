#include <iostream>
#include <string>
#include <vector>
#include <concepts>
#include <functional>
#include <cstddef>
#include <mutex>
using namespace std;

// 属性
// 基本概念及定义
// 使⽤  concept  关键字来定义概念
// template-parameter-list 是模板参数列表
// concept-name 是概念的名称
// constraint-expression 是⼀个可以被求值为 bool 的常量表达式（通常是各种约束的组合）
//
//template <template - parameter - list>
//concept concept-name = constraint-expression;


// 常⻅的⼏种概念定义
// 方式1：使用标准库类型萃取
//template<typename T>
//concept Integral = std::is_integral_v<T>;
//
//// 方式2：简单常量表达式
//template<typename T>
//concept SmallType = sizeof(T) <= 4;
//
//// 方式3：简单的requires子句
//template<typename T>
//concept Incrementable = requires(T t) {
//	++t;
//	t++;
//};


// requires表达式的四种形式
// 模板：
//template<typename T>
//concept ConceptName = requires(parameter - list) {
//	requirement - seq;
//}

// 可以将 requirement - seq;理解为是否符合要求的bool表达式
// 简单要求
//template<typename T>
//concept Addable = requires(T a, T b) {
//	a + b;
//};
//
//// 类型要求
//// 检查某个嵌套类型是否存在
//template<typename T>
//concept HasValueType = requires{
//	typename T::iterator;
//	typename T::value_type;
//};
//
//// 复合要求
//template<typename T>
//concept ConvertibleAddable = requires(T a, T b) {
//	{ a + b }->std::convertible_to<T>;
//	{ a += b } noexcept->std::same_as<T&>;
//};
//
//// 嵌套要求
//template<typename T>
//concept ComlexConcept = requires(T t) {
//	requires sizeof(T) <= sizeof(long);
//	requires std::is_class_v<T>;
//};
//
//template<Addable T>
//void f1(const T& x1, const T& x2)
//{
//	T ret = x1 + x2;
//	cout << ret << endl;
//}
//
//template<HasValueType T>
//void f2(const T& x)
//{
//}
//
//template<ConvertibleAddable T>
//void f3(T& x1, const T& x2)
//{
//	T ret = x1 + x2;
//	cout << ret << endl;
//
//	x1 += x2;
//	cout << x1 << endl;
//}
//
//template<ComlexConcept T>
//void f4(const T& x)
//{
//}
//
//int main()
//{
//	f1(1, 2);
//	f1("xxx", "yyy");
//
//	f2(std::vector<int>{1, 2, 3});
//	f2(1);
//
//	std::string s1("111");
//	f3(s1, std::string("222"));
//	int i = 1;
//	f3(i, 2);
//
//	f4(1);
//	f4(std::vector<int>{1, 2, 3});
//	f4(std::less<int>());
//
//	return 0;
//}


// 约束的使⽤⽅式
// 这里主要是介绍标准库中提供的属性，以及配合c++11的类型萃取进行使用
//
//// 定义一个要求T是整形的概念
//template<class T>
//concept Integral = std::is_integral_v<T>;
//
//template<class T>
//concept Float = std::is_floating_point_v<T>;
//
//// 模板参数后直接使用
//template<Integral T>
//void f1(T x)
//{
//	cout << "有 concepts 约束" << endl;
//}
//
//// requires子句
//template<typename T>
//requires Integral<T> || Float<T>
//void f2(T x) {}
//
//// 尾置requires子句
//template<typename T>
//void f3(T x) requires Integral<T> || Float<T> {}
//
//// 临时约束 使用requires reuqires
//template<typename T>
//requires requires(T x) { x.size();x + x; }
//void f4(T x) {};
//
//// 5、auto占位符约束
//void f5(Integral auto x) {}
//
//int main()
//{
//	// 符合concept要求则实例化调⽤对应的函数模板
//	f1(1);
//	// 不符合concept要求，报错
//	f1("xxx");
//	return 0;
//}


// 约束的类型
// 1、原子约束，是不可再分的约束表达式
// 2、合取，逻辑与，所有约束都必须为  true ，整个合取约束才为  true ，使⽤  &&  运算符连接多个原子约束。
// 3、析取，逻辑或，多个约束中⾄少有⼀个为  true ，整个析取约束就为  true ，使⽤ || 运算符连接多个约束。
// 4、折叠扩展约束，可变参数包的约束扩展，对参数包的多个参数进⾏包扩展的约束，C++26才开始⽀持。
//
//// 1. 逻辑与(&&)
//template<typename T>
//concept IntegralAndPrintable = std::integral<T> && requires(T t) {
//	std::cout << t;
//};
//
//// 2. 逻辑或(||)
//template<typename T>
//concept Number = std::integral<T> || std::floating_point<T>;
//
//// 3. 逻辑⾮(!)
//template<typename T>
//concept NonPointer = !std::is_pointer_v<T>;
//
//// 4. 折叠扩展约束，折叠扩展约束就是可变参数包的扩展，C++26才开始⽀持
//template <class T> concept A = std::is_move_constructible_v<T>;
//template <class T> concept B = std::is_copy_constructible_v<T>;
//template <class T> concept C = A<T> && B<T>;
//template <class... T>
//	requires (C<T> && ...) void g(T...) {
//	cout << "g()->C" << endl;
//}
//
//int main()
//{
//	//g(unique_ptr<int>());
//	g(1.1);
//	g(1, 2, string());
//	return 0;
//}


// 约束的偏序规则
// 偏序规则的核⼼是：如果约束A包含（蕴含）约束B，那么A⽐B "更受约束"。这意味着任何满⾜A的类型也⼀定会满⾜B，但满⾜ B 的类型不⼀定满⾜A。
// 当两个模板匹配时，编译器会选择"更受约束"的那一个
//
//// 定义一个要求T是整形的概念
//template<class T>
//concept Integral = std::is_integral_v<T>;
//
//// 模板参数后直接使用
//template<Integral T>
//void f(T x)
//{
//	cout << "有 concepts 约束" << endl;
//}
//
//template<class T>
//void f(T x)
//{
//	cout << "无 concepts 约束" << endl;
//}
//
//template<class T> concept A = std::is_move_constructible_v<T>;
//template<class T> concept B = std::is_copy_constructible_v<T>;
//template<class T> concept C = A<T> && B<T>;
//
//template<class T>
//	requires A<T> void g(T x)
//{
//	cout << "g()->A" << endl;
//}
//
//template<class T>
//	requires C<T> void g(T x)
//{
//	cout << "g()->C" << endl;
//}
//
//int main()
//{
//	// 符合concept要求则实例化调⽤对应的函数模板
//	f(1);
//	// 不符合concept要求，查找⽆concept要求的模板实例化调⽤，没找到则报错
//	f("xxx");
//	// 这⾥同时满⾜A和B，会优先匹配C
//	g(1.1);
//	// 这⾥不满⾜C，只满⾜A，会匹配A
//	g(std::unique_ptr<int>());
//
//	return 0;
//}

// 概念 HashType 的声明可以被符合以下条件的任意类型 T 满⾜：
// 对于 T 类型的值 a，表达式 std::hash<T>{}(a) 可以编译并且它的结果可以转换到
// std::size_t
//template<typename T>
//concept HashType = requires(T a)
//{
//	{ std::hash<T>{}(a) }->std::convertible_to<size_t>;
//};

// 受约束的类模板
//template<HashType K,class HashFunc = std::hash<K>>
//class hashmap
//{
//public:
//	bool insert(const K& key)
//	{
//		size_t hashi = HashFunc()(key);
//	}
//};
//
//int main()
//{
//	hashmap<int> hm1;
//	hashmap<string> hm2;
//
//	return 0;
//}

// 多种复杂条件组合和嵌套的
//template<typename T>
//concept PrintableRange = requires(T t) {
//	{ t.begin() }->std::same_as<typename T::iterator>;
//	{ t.end() }->std::same_as<typename T::iterator>;
//		requires std::integral<typename T::value_type>;
//		requires requires(typename T::value_type e) { cout << e; };
//};
//
//template<PrintableRange R>
//void print_range(const R& r)
//{
//	for (const auto& e : r)
//	{
//		cout << e << " ";
//	}
//	cout << endl;
//}
//
//int main()
//{
//	vector<int> v{ 1,2,3 };
//	print_range(v);
//
//	std::vector<std::mutex> vm;
//	// print_range(vm); // 错误: 不满⾜PrintableRange
//
//	return 0;
//}

// 使⽤概念解决⼀些模板匹配问题
//template<typename T>
//concept IteratorType = requires(T it)
//{
//	++it;
//	*it;
//};
//
//namespace bit
//{
//	template<class T>
//	class vector
//	{
//	public:
//		typedef T* iterator;
//		// 强制编译器⽣成默认构造
//		vector() = default;
//		// 函数模板
//		// 任意类型容器迭代器初始化
//		//template <IteratorType InputIterator>
//		template <typename InputIterator>
//		vector(InputIterator first, InputIterator last)
//		{
//			while (first != last)
//			{
//				push_back(*first);
//				++first;
//			}
//		} 
//		vector(size_t n, const T& val = T())
//		{
//		}
//		void push_back(const T& x)
//		{
//		}
//	private:
//		iterator _start = nullptr;
//		iterator _finish = nullptr;
//		iterator _endofstorage = nullptr;
//	};
//} 
//
//int main()
//{
//	bit::vector<int> v7(10, 1);
//	bit::vector<size_t> v9(10, 1);
//
//	return 0;
//}

// SFINAE是Substitution Failure Is Not An Error的缩写，翻译为替换失败不是错误，
// 通过模板替换失败静默排除候选函数，实现编译期条件分支。本质是技巧性机制 ，依赖模板实例化规则如std::enable_if、decltype等

// Concepts直接声明模板参数的语义约束（如“类型必须可⽐较”），提供显式接⼝描述。⽬标是提升代码可读性和编译错误信息
// SFINAE代码冗⻓且晦涩，Concepts是SFINAE的官⽅替代⽅案，解决了后者在可维护性和表达⼒上的缺陷

//// C++17：使⽤enable_if约束整型参数
//template<typename T, typename = std::enable_if_t<std::is_integral_v<T>>>
//void foo(T x) {}
// 


//// C++20：使⽤concept约束
//template<std::integral T>
//void foo(T x) {}
// 概念本质上是⼀个编译时谓词，⽤于验证模板参数是否满⾜特定要求。概念会在模板实例化前检查类型是否满⾜条件