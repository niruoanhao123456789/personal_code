#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <optional>
using namespace std;


// std::optional
// 需包含<optional>
// std::optional<T>  是⼀个类模板，它表⽰⼀个可能包含⼀个类型为  T  的值，也可能不包含任何值（即“空”状态）。
// 它是⼀种类型安全的⽅式，⽤来替代诸如“返回特殊值（如 - 1, nullptr,EOF 等）”或“使⽤输出参数”等传统模式
// 
// 在没有optional前，处理可能没有返回值的做法：
// 返回特殊值：例如  find  函数返回  -1  或  string::npos ，返回  nullptr  指针等。问题在于：这些特殊值没有类型安全保证，调⽤者很容易忘记检查，代码可读性差。
// 使⽤输出参数：通过引⽤传递参数来存储结果，函数本⾝返回⼀个  bool  表⽰成功与否。语法笨拙，不够直观。
// 抛出异常：并⾮所有“⽆结果”的情况都是异常，有时它只是⼀个正常的、可预期的分⽀。使⽤异常来处理控制流可能开销较⼤且不直观
//
//void test_example1()
//{
//	// 定义optional对象
//	optional<int> maybeInt; // 初始值为空
//	optional<string> maybeString = "hello"; // 有初始值
//	optional<double> empty = std::nullopt; // 显示设置为空
//
//	// 检查是否有值
//	if (maybeInt.has_value())
//		cout << "has value1" << endl;
//
//	// 更简洁的写法
//	if (maybeString)
//		cout << "has value2" << *maybeString << endl;
//
//	// 访问值
//	// 安全访问 - ⽆值时抛出 std::bad_optional_access
//	try
//	{
//		int val = maybeInt.value();
//	}
//	catch (const std::bad_optional_access& e)
//	{
//		cout << e.what() << endl;
//	}
//
//	maybeInt = 1;
//	// 不安全但快速的访问，无值行为未定义
//	int value1 = *maybeInt;
//
//	// 带默认值的访问
//	int value2 = maybeInt.value_or(2); // 要求无值时返回2
//	cout << value2 << endl;
//
//	// 修改值
//	maybeInt = 42;
//	maybeInt = nullopt; // 设为空
//	maybeInt.reset();   // 设为空
//}
//
//void test_example2()
//{
//	// 查找一个顶点对应的下标编号
//	std::unordered_map<string, int> indexMap = { { "张庄",1 },{ "王村",2 },{ "李家村",3}, {"王家坪",3} };
//	auto findIndex = [&indexMap](const string& str)->std::optional<int> {
//		auto it = indexMap.find(str);
//		if (it != indexMap.end())
//			return it->second;
//		else
//			return nullopt;
//		};
//
//	string x;
//	cin >> x;
//	std::optional<int> index = findIndex(x);
//	if (index)
//	{
//		std::cout << x << "对应的编号为:" << *index << std::endl;
//	} 
//	else
//	{
//		std::cout << x << "是⾮法顶点" << std::endl;
//	}
//
//	std::vector<std::string> v = { "张庄", "李庄", "" };
//	auto access = [&v](int i)-> std::optional<std::string>
//		{
//			if (i < v.size())
//			{
//				return v[i];
//			}
//			else
//			{
//				// 以前的语法这⾥函数只能⽤抛异常或者断言方式处理i越界的情况
//				// i越界不能返回""，因为正常数据可能就是"",无法区分
//				std::nullopt;
//			}
//		};
//}
//
//int main()
//{
//	test_example1();
//	test_example2();
//
//	return 0;
//}