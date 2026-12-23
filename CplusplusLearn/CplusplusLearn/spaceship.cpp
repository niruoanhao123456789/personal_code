#include<iostream>

// C++20 引⼊了⼀种新的⽐较运算符  <=> ，称为"三路⽐较运算符"或"太空船运算符"(spaceship operator)。
// 它提供了⼀种统⼀的⽅式来⽐较两个值，并可以同时确定它们的⼩于、等于、⼤于关系

// 基础语法
// auto result = a <=> b; 
// 返回⼀个⽐较结果对象，类型通常是  std::strong_ordering 、std::weak_ordering  或  std::partial_ordering  之⼀
// 
// ⽐较运算符返回对象类型值和字⾯量 0 之间间定义⽐较重载⽀持，
// ⽀持⽤表达式 a <=> b == 0 或 a <=> b < 0 或 a <=> b > 0 或 a <=> b <= 0 或 a <=> b >= 0 转换三路⽐较的结果为布尔关系，来判断⽐较结果
//
//  std::strong_ordering （强序）如果两个值⽐较相等，则它们完全等价且可相互替换； 
// std::weak_ordering （弱序）相等的值不可相互替换，它们只是按照某种标准"等价"。 
// std::partial_ordering （偏序）允许存在“不可⽐较”的值

//int main()
//{
//	int a = 0, b = 0;
//	std::cin >> a >> b;
//	auto ret = a <=> b;
//	if (ret < 0)
//		std::cout << "a < b" << std::endl;
//	else if (ret == 0)
//		std::cout << "a == b" << std::endl;
//	else
//		std::cout << "a > b" << std::endl;
//
//	return 0;
//
//	return 0;
//}


// 我们可以为每个类重载<=>运算符，跟之前运算符重载类似，⼀般重载为成员函数。
// 原型如下：
// auto operator<=>(const T& other) const
// auto operator<=>(const T&) const = default; 强制编译器⾃动⽣成T类型的 <=> 运算符重载，但是前提是T类型的成员变量都⽀持 <=>
//
//class Point {
//	int _x, _y;
//public:
//	Point(int x=0,int y=0)
//		:_x(x),_y(y)
//	{ }
//
//	auto operator<=>(const Point& other) const = default;
//};
//
//int main()
//{
//	Point p1{ 1,2 }, p2{ 1,3 };
//	auto ret = p1 <=> p2;
//	if (ret > 0)
//		std::cout << ">" << '\n';
//	else if (ret < 0)
//		std::cout << "<" << '\n';
//	else
//		std::cout << "==" << '\n';
//
//	// 当为类定义 <=> 运算符时，编译器可以⾃动⽣成其他⽐较运算符(== , != , <, <= , >, >= )
//	if (p1 < p2)
//		std::cout << "<" << '\n';
//	else if (p1 > p2)
//		std::cout << ">" << '\n';
//	else
//		std::cout << "==" << '\n';
//
//	return 0;
//}


// std::strong_ordering (强序) 
// 最严格的⽐较类别,等价的值完全不可区分（可以互相替换⽽不改变程序⾏为）定义的四个静态值对应三种⽐较结果：
// less(a < b)
// equal(a == b) 、equivalent(与 equal 相同语义)
// greater(a > b)

// std::weak_ordering (弱序)
// ⽐强序稍弱的⽐较类别，等价的值不完全可区分（不能保证互换不影响程序⾏为），定义的四个静态值对应三种⽐较结果：
// less(a < b)
// equivalent(a ≈ b，等价但不⼀定相等)
// greater(a > b)
// 适⽤场景：不区分⼤⼩写的字符串⽐较，忽略某些⾮关键成员变量的⽐较，按某种规范化形式⽐较（如忽略空格、标点）

//  std::partial_ordering (偏序) 
// 最宽松的⽐较类别，允许不可⽐较的情况（如浮点数中的 NaN），包含四个可能的值：
// less(a < b)
// equivalent(a ≈ b)
// greater(a > b)
// unordered(a 和 b 不可⽐较)
// 适⽤场景： 浮点数（包含 NaN）、特殊数学概念（如复数的⼤⼩⽐较）
//
// is_eq/is_neq/is_lt/is_lteq/is_gt/is_gte
//
// std::compare_three_way  是 C++20 引⼊的⼀个函数对象，它统⼀使⽤  <=>  三路⽐较运算符来进⾏⽐较。