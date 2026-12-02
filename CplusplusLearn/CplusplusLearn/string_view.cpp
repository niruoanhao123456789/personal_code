#include <iostream>
#include <string>
#include <string_view>
#include <vector>
#include <chrono>

using namespace std;

// std::string_view  是 C++17 标准库中引⼊的⼀个⾮拥有（non-owning） 的字符串视图类。
// 它提供了⼀种轻量级的⽅式来“查看”⼀个已有的字符串（或字符数组），⽽⽆需复制其内容

// std::string_view 主要提供string读相关的接⼝，不提供写相关的接⼝
// std::string_view设计思路是⾮拥有空间和数据，底层不分配内存，只保存原始字符串的指针和⻓度；
// ⽆所有权，不负责字符串的⽣命周期管理；const视图只能观察，不能修改底层字符

//void Print(string_view sv)
//{
//	cout << "String view: " << sv << endl;
//	cout << "Length: "<< sv.size() << endl;
//
//	for (size_t i = 0;i < sv.size();i++)
//	{
//		cout << sv[i] << " ";
//	}
//	cout << endl;
//
//	for (auto& ch : sv)
//	{
//		cout << ch << endl;
//	}
//	cout << endl;
//}
//
//int main()
//{
//	string_view sv1("hello world");
//	Print(sv1);
//
//	string str = "string_view";
//	string_view sv2(str);
//	Print(sv2);
//
//	string_view sv3(str.c_str() + 6, 6);
//	Print(sv3);
//
//	// 从字面量构造
//	using namespace std::literals;
//	string_view sv4 = "Literal"sv;
//	Print(sv4);
//
//	return 0;
//}


// 使⽤场景1：const std::string&做形参，下⾯传字⾯量串会构造⼀个临时对象
// std::string_view做形参，下⾯不会构造临时对象。
// void process_string(const std::string& s)
//void process_string(string_view sv)
//{
//	// 处理字符串，无需关心原始类型
//}
//
//// 使⽤场景2：解析字符串处理，使⽤std::string_view做为参数和返回值，零拷⻉
//// 如果使⽤std::string那么在传参和传值返回都要构造对象
//string_view extract_str(string_view input, char delimiter)
//{
//	size_t pos = input.find(delimiter);
//	return input.substr(0, pos);
//}
//
//// 继续分割字符串
//vector<string_view> split(string_view str, char delimiter)
//{
//	vector<string_view> result;
//	size_t start = 0;
//	size_t end = str.find(delimiter);
//
//	while (end != string_view::npos)
//	{
//		result.emplace_back(str.substr(start, end - start));
//		start = end + 1;
//		end = str.find(delimiter, start);
//	}
//
//	result.emplace_back(str.substr(start));
//	return result;
//}
//
//int main()
//{
//	// 可以接受各种字符串类型
//	process_string("C-string");
//	std::string s("std::string");
//	process_string(s);
//	const char* str = "https://chat.deepseek.com/a/chat/s/4ae60e97-d7b0-4542-aadd - 5f82d76e74e7";
//	std::string_view sv = extract_str(str, ':');
//	std::cout << sv << std::endl;
//	auto v = split(str + 9, '/');
//
//	for (auto e : v)
//	{
//		std::cout << e << std::endl;
//	}
//
//	std::cout << std::endl;
//
//	return 0;
//}


//  string_view和strings字符串传参性能对⽐测试
//void process_string(const std::string& s) {
//} 
//
//// 使⽤std::string_view参数
//void process_string_view(std::string_view sv) {
//} 
//
//int main() {
//	const int N = 100'0000;
//	std::string long_str = "This is a very long string...";
//	// 测试std::string参数
//	auto start1 = std::chrono::high_resolution_clock::now();
//	for (int i = 0; i < N; ++i) {
//		process_string(long_str); // ⽆额外开销
//		process_string("literal"); // 创建临时string
//	} 
//	auto end1 = std::chrono::high_resolution_clock::now();
//	// 测试std::string_view参数
//	auto start2 = std::chrono::high_resolution_clock::now();
//	for (int i = 0; i < N; ++i) {
//		process_string_view(long_str); // 隐式转换
//		process_string_view("literal"); // ⽆临时对象
//	} 
//	auto end2 = std::chrono::high_resolution_clock::now();
//	auto duration1 = std::chrono::duration_cast<std::chrono::milliseconds>
//		(end1 - start1);
//	auto duration2 = std::chrono::duration_cast<std::chrono::milliseconds>
//		(end2 - start2);
//	std::cout << "std::string: " << duration1.count() << "ms\n";
//	std::cout << "std::string_view: " << duration2.count() << "ms\n";
//
//	return 0;
//}

// 使⽤std::string_view需要注意⽣命周期的管理，std::string_view对象⽣命周期不要超过指向的std::string对象的声明周期
// 不⼀定以空字符( '\0' )终⽌：  sv.data()  返回的指针不⼀定指向⼀个以  '\0'  结尾的字符串。
// 如果你需要传递给⼀个期望 C⻛格字符串（以  '\0'  结尾）的API，这是不安全的。
// 你必须确保视图本⾝以  '\0'  结尾，或者⼿动创建⼀个以  '\0'  结尾的副本（例如使⽤std::string(sv)
//string_view get_view()
//{
//	string temp = "Temporary string";
//	return temp; // 严重错误！temp将被销毁
//}
//
//void error_example1()
//{
//	string_view sv = get_view();
//	cout << sv << endl;
//}
//
//void error_example2()
//{
//	char buffer[] = { 'T', 'e', 's', 't', '.', 't', 'x', 't' }; // 不是空终⽌的
//	std::string_view sv(buffer, 4); // 正确指定⻓度
//	std::cout << sv << std::endl;
//	std::string_view filename(buffer);
//	FILE* fout = fopen(filename.data(), "w");
//	if (fout != NULL)
//	{
//		fputs("fopen example", fout);
//		fclose(fout);
//	} 
//	else
//	{
//		perror("fopen fail");
//	}
//}
//
//void error_example3()
//{
//	std::string str = "Hello";
//	std::string_view sv = str;
//	// 修改原始字符串会使string_view失效
//	str[0] = 'h'; // 合法，sv仍然有效
//	std::cout << sv << std::endl;
//	str = "New value 111111111111111111111111"; // 可能导致重新分配，使sv失效
//	std::cout << sv << std::endl;
//}
//
//int main()
//{
//	error_example1();
//	error_example2();
//	error_example3();
//
//	return 0;
//}