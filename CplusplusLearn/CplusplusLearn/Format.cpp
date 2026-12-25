#include <iostream>
#include <cstdio>
#include <format>
#include <string>
#include <list>
#include <vector>
#include <iterator>
#include <string_view>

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

//int main()
//{
//	int num = 42;
//	std::cout << std::format("|{:06}|\n", num);
//	std::cout << std::format("|{:08}|\n", num);
//
//	std::cout << std::format("|{:08.2f}|\n", 3.14);
//
//	std::string text = "hello";
//	int number = 123;
//	
//	// 固定宽度
//	std::cout << std::format("|{:10}|\n", text);
//	std::cout << std::format("|{:10}|\n", number);
//
//	// 动态宽度
//	int width = 15;
//
//	std::cout << std::format("|{:{}}|\n", text, width);
//	std::cout << std::format("|{:{}}|\n", number, width);
//
//	// 结合对齐
//	std::cout << std::format("|{:>10}|\n", text);
//	std::cout << std::format("|{:<10}|\n", number);
//
//	// 浮点数精度
//	double pi = 3.141592653589793;
//	std::cout << std::format("默认: {}\n", pi); // 默认:3.141592653589793
//	std::cout << std::format("两位⼩数: {:.2f}\n", pi); // 两位⼩数: 3.14
//	std::cout << std::format("五位⼩数: {:.5f}\n", pi); // 五位⼩数: 3.14159
//	// 科学计数法精度
//	std::cout << std::format("科学计数: {:.2e}\n", pi); // 科学计数:3.14e+00
//	// 字符串精度（最⼤字符数）
//	std::string long_text = "Hello, World!";
//	std::cout << std::format("截断: {:.5}\n", long_text); // 截断: Hello
//	// 通⽤格式，保留⼏位有效数字
//	std::cout << std::format("通⽤: {:.4g}\n", 123.456); // 通⽤: 123
//	std::cout << std::format("通⽤: {:.3g}\n", 0.00123); // 通⽤: 0.00123
//
//	return 0;
//}

// 类型  [type] ，指定如何解释和格式化数据
//int main()
//{
//	int num = 42;
//
//	std::cout << std::format("⼗进制: {}\n", num); // ⼗进制: 42
//	std::cout << std::format("⼆进制: {:b}\n", num); // ⼆进制: 101010
//	std::cout << std::format("⼆进制: {:#B}\n", num); // ⼆进制: 0B101010
//	std::cout << std::format("⼋进制: {:o}\n", num); // ⼋进制: 52
//	std::cout << std::format("⼗六进制: {:x}\n", num); // ⼗六进制: 2a
//	std::cout << std::format("⼗六进制: {:X}\n", num); // ⼗六进制: 2A
//
//	double value = 123.456789;
//
//	std::cout << std::format("默认: {}\n", value); // 默认: 123.456789
//	std::cout << std::format("定点: {:f}\n", value); // 定点: 123.456789
//	std::cout << std::format("科学: {:e}\n", value); // 科学:1.234568e+02
//	std::cout << std::format("通⽤: {:g}\n", value); // 通⽤: 123.457
//	std::cout << std::format("⼗六进制: {:a}\n", value); // ⼗六进制:0x1.edd3c07fb4b69p+6
//
//	// ⼤写版本
//	std::cout << std::format("科学: {:E}\n", value); // 科学:1.234568E+02
//	std::cout << std::format("⼗六进制: {:A}\n", value); // ⼗六进制:0X1.EDD3C07FB4B69P+6
//
//	char ch = 'A';
//	const char* cstr = "Hello";
//	std::string str = "World";
//
//	std::cout << std::format("字符: {}\n", ch); // 字符: A
//	std::cout << std::format("C字符串: {}\n", cstr); // C字符串: Hello
//	std::cout << std::format("字符串: {}\n", str); // 字符串: World
//	std::cout << std::format("字符ASCII: {:d}\n", ch); // 字符ASCII: 65
//	std::cout << std::format("字符⼗六进制: {:x}\n", ch); // 字符⼗六进制: 41
//
//	bool flag = true;
//	std::cout << std::format("默认: {}\n", flag); // 默认: true
//	std::cout << std::format("数字: {:d}\n", flag); // 数字: 1
//	std::cout << std::format("字符串: {:s}\n", flag); // 字符串: true
//
//	return 0;
//}

// format_to⽤法跟format类似，这个函数将格式化结果输出到⼀个迭代器指定的输出缓冲区，避免了拷⻉  std::string  对象的开销，对于⾼性能场景⾮常有⽤。
// 
// std::formatted_size  函数计算格式化后的字符串⼤⼩（字符数），⽽不实际⽣成字符串。这在需要预先分配精确⼤⼩的缓冲区时⾮常有⽤。
// 
// format_to_n类似于 format_to ，但会限制最⼤输出字符数，防⽌缓冲区溢出

//int main()
//{
//	std::string str1;
//	str1.resize(100);
//
//	auto iter = std::format_to(str1.begin(), "hello ,{}! Thr answer is {}.\n", "world", 42);
//
//	// 计算实际写入的字符数，并调整string大小
//	str1.resize(iter - str1.begin());
//	std::cout << str1 << std::endl;
//
//	// 不确定format的串是多⻓
//	// std::back_inserter 是⼀个函数模板，它创建⼀个输出迭代器，当向这个迭代器赋值时，它会⾃动调⽤容器的 push_back ⽅法来添加元素
//	std::string str2;
//	std::format_to(std::back_inserter(str2), "hello, {}! The answer is {}.", "world", 42);
//
//	std::vector<int> vec;
//	auto inserter = std::back_inserter(vec);
//
//	*inserter = 10; // 底层会转换为调⽤vec.push_back(10)
//	*inserter = 20;
//	*inserter = 30;
//
//	for (int x : vec)
//		std::cout << x << " ";
//	std::cout << std::endl;
//
//	// 直接插入到输出流
//	std::format_to(std::ostream_iterator<char>(std::cout), "hello, {}! The answer is {}.\n", "world", 42);
//
//	// 会限制最⼤输出字符数，防⽌缓冲区溢出。
//	std::string str3;
//	str3.resize(20);
//	// 使⽤ string 的迭代器作为输出位置
//	std::format_to_n(str3.begin(), 20, "Hello, {}! The answer is {}.", "World",42);
//	std::cout << str3 << std::endl; // 输出被截断的字符串
//
//
//	return 0;
//}


// std::vformat  跟  std::format  的功能⼀样，不过他的两个参数不太⼀样，第⼀个是string_view，
// 第⼆个是打包的参数包(std::format_args) ⽽不是可变参数列表，主要⽤于需要将格式化参数打包后传递的场景
//
// std::make_format_args 的设计是为了存储参数的引⽤⽽不是拷⻉值，如果允许右值，会导致悬空引⽤，
// 所以他的参数必须是左值⽽不能是右值，另外也要注意他打包的参数的⽣命周期问题，
// 如果format_args对象的⽣命周期超过了打包参数的⽣命周期，也会存在问题

int main()
{
	std::string_view format_str = "hello, {}! the answer is {}.";

	const char* str = "hello world";
	int x = 42;
	auto args = std::make_format_args(str, x);

	// 使用参数包进行格式化
	std::string ret = std::vformat(format_str, args);
	std::cout << ret << std::endl;

	return 0;
}

