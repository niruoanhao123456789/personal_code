
// 跟之前类似模块分为声明⽂件和实现⽂件，声明⽂件后缀⼀般为.ixx或者.cppm，C++标准没有对这
// 个后缀给严格的规定，⼀般是编译器⾃⼰定义的，MSVC(Visual Studio)系列下⾯⼀般为.ixx，但是
// 使⽤.cppm也是可以的；实现⽂件⼀般为.cpp

// 模块声明⽂件开头添加  export module 模块名 。声明⽂件中需要给外部使⽤的类型/函数/变量等需要⽤ export 声明 导出，否则外部不能使⽤。
// 模块实现⽂件开头添加  module 模块名 。
// 模块使⽤⽂件中 import 模块名

// 在⼀个模块单元中，你只能有module和import指令，不能有#include或其他预处理指令
// 全局模块⽚段就是为了解决这个⽭盾⽽⽣的。 它为你提供了⼀个“安全区”，可以在模块单元正式内容开始之前，放置这些必须的预处理指令

// 导入自定义模块
// import mymath;
//
//#include <iostream>
//#include <vector>
//
//int main()
//{
//	std::cout << hello() << std::endl;
//
//	// world未导出外部不能使⽤
//	//std::cout << world() << std::endl;
//
//	std::cout << bit::add(2, 3) << std::endl;
//
//	A aa;
//	aa.f1();
//
//	std::vector<int> v = { 1,2,3,4 };
//	for (auto& e : v)
//	{
//		std::cout << e << " ";
//	}
//	std::cout << std::endl;
//
//	return 0;
//}