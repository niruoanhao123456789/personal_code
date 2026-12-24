#include <iostream>
#include <cstdio>
#include <format>
#include <string>
#include <list>
#include <vector>

// <format> 头⽂件提供了⼀个现代、类型安全、⾼性能的⽂本格式化⽅法，旨在取代 C ⻛格的printf系列函数和 C++ 传统的iostream 系列类在某些场景下的使⽤
// std::format  的⽬标是兼具  printf  的性能、简洁性和  iostream  的类型安全性
// 
// format 函数，接受⼀个格式化字符串和⼀系列参数，返回⼀个格式化后的 std::string，格式化字符串中任何类型都使⽤{}作为占位符。

//int main()
//{
//	std::string name = "Alice";
//	int age = 20;
//	double salary = 85000.5;
//
//	// 1. 默认位置参数（按顺序替换）
//	// 这⾥的{}的个数和参数个数必须匹配，如果参数不够会抛异常，参数少了没格式化到字符串中
//	auto str1 = std::format("hello, {}! You are {} years old.", name, age);
//	std::cout << str1 << std::endl;
//
//	// 2. 位置索引参数（可以指定顺序，重复使⽤）
//	auto str2 = std::format("hello, {0}! {0} is {1} years old.", name, age);
//	std::cout << str2 << std::endl;
//
//	// / 3. 格式化说明（类似于 printf 的 %f, %.2f 等）
//	auto str3 = std::format("Salary:{:.2f}", salary);
//	std::cout << str3 << std::endl;
//
//	// C++23 才开始⽀持STL容器的format
//	std::vector<int> v = { 1,2,3,4 };
//	std::list<double> lt = { 10.1, 10.2, 10.3 };
//	auto str4 = std::format("vector:{}\nlist:{}\n", v, lt);
//	std::cout << str4 << std::endl;
//
//	return 0;
//}

// format 的格式化字符串中的占位符基本结构如下： {[arg_id][:format_spec]}
// arg_id ：参数索引（可选）

// format_spec ：格式说明符（可选） 
// [[fill]align][sign][#][0][width] [.precision][type]
// 
// 填充和对⻬ [[fill]align]
// 对⻬选项：
// < ：左对⻬
// > ：右对⻬
// ^ ：居中对⻬

//int main()
//{
//	// 基本对⻬
//	std::cout << std::format("|{:<10}|", "left")<<"\n";
//
//	std::cout << std::format("|{:>10}|", "right")<<"\n";
//
//	std::cout << std::format("|{:^10}|", "center") << "\n";
//
//	// ⾃定义填充字符
//	std::cout << std::format("|{:*<10}|", "left") << std::endl;
//
//	// 数字对⻬
//	std::cout << std::format("|{:0>5}|", 42) << std::endl;
//
//	return 0;
//}

// 符号控制  [sign]  
// 符号选项：
// + ：总是显⽰符号（正负号都显⽰）
// - ：仅显⽰负号（默认⾏为）
// 空格 ：正数前加空格，负数前加负号

//int main()
//{
//	int positive = 42;
//	int negative = -42;
//	std::cout << std::format("默认: {}{}\n", positive, negative);
//	
//	std::cout << std::format("总是显示符号: {:+}{:+}\n", positive, negative);
//
//	std::cout << std::format("空格: {: }{: }\n", positive, negative);
//
//	double fp_positive = 3.14;
//	double fp_negative = -2.71;
//	std::cout << std::format("浮点数: {:+} {:+}\n", fp_positive,fp_negative);
//
//	return 0;
//}

// 替代形式  [#] ，对于不同的类型， #  有不同的效果
//int main()
//{
//	int decimal = 42;
//	int hex = 255;
//	double fp = 10.0;
//	// 整数：显示进制前缀
//	std::cout << std::format("十六进制: {:#x}\n", hex);
//	std::cout << std::format("八进制: {:#o}\n", decimal);
//	std::cout << std::format("二进制: {:#b}\n", decimal);
//
//	// 浮点数：强制显示小数点
//	std::cout << std::format("浮点数: {:#.0f}\n", fp);
//	std::cout << std::format("科学记数: {:#.0e}\n", fp);
//
//	return 0;
//}


// 零填充  [0]  相当于设置  fill=0  和  align=>  
// 宽度[width]  指定最⼩字段宽度
// 精度[.precision]  对于不同的类型，精度有不同的含义

int main()
{
	int num = 42;
	std::cout << std::format("|{:06}|\n", num);
	std::cout << std::format("|{:08}|\n", num);

	std::cout << std::format("|{:08.2f}|\n", 3.14);

	std::string text = "hello";
	int number = 123;
	
	// 固定宽度
	std::cout << std::format("|{:10}|\n", text);
	std::cout << std::format("|{:10}|\n", number);

	// 动态宽度
	int width = 15;


	return 0;
}