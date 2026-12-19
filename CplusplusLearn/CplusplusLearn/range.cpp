#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <ranges>
#include <sstream>
#include <fstream>
#include <cmath>
#include <thread>
#include <iomanip>
#include <unordered_map>

using namespace std;

// Range 是指可以迭代的元素序列，它可以是：
// 容器（如  std::vector, std::list ）
// 原⽣数组
// 定义了begin和end迭代器的序列
// ⽣成器⽣成的序列
// 任何满⾜  std::ranges::range  概念的类型都是 Range。


// Ranges 的核⼼优势 
// 1. 更简洁的语法：不再需要显式使⽤ begin / end
// 2. 惰性求值：视图操作不会⽴即执⾏
// 3. 可组合性：可以链式调⽤多个操作
// 4. 安全性增强：减少迭代器失效等问题


// Range 视图
// 特性：惰性求值(只在需要时计算) ，非拥有(不管理内存) 

// 适配器视图(Adaptors) 
// 这些视图通过管道操作符( | )组合： auto result = range | view1 | view2 | view3;

// 常⻅的适配器视图
// filter：过滤元素
// transform：转换元素
// take：取前N个元素
// drop：跳过前N个元素
// reverse：反转序列

//int main()
//{
//	std::vector<int> numbers = { 1,2,3,4,5 };
//	auto even = numbers | std::views::filter([](int x) {return x % 2 == 0;});
//	
//	//auto even = std::views::filter(numbers, [](int x) { return x % 2 == 0;});
//	//auto even = std::ranges::filter_view(numbers, [](int x) { return x % 2 == 0; });
//	//std::cout << typeid(even).name() << std::endl; 
//
//	auto squared = numbers | std::views::transform([](int x) { return x * x;
//		});
//	auto first3 = numbers | std::views::take(3);
//	auto after2 = numbers | std::views::drop(2);
//	auto reversed = numbers | std::views::reverse;
//
//	// 将这⾥范围for遍历视图对象依次替换为上⾯的视图对象
//	for (auto e : even)
//	{
//		std::cout << e << " ";
//	} 
//	std::cout << '\n';
//
//	// 视图可以链式组合：
//	auto result = numbers
//		| std::views::filter([](int x) { return x > 2; })
//		| std::views::transform([](int x) { return x * 2; })
//		| std::views::take(2);
//	for (auto e : result)
//	{
//		std::cout << e << " ";
//	} 
//	std::cout << '\n';
//
//	return 0;
//}


// ⼯⼚视图(Factories) 
// 范围⼯⼚视图(Range Factory Views)是C++20 Ranges库中⼀类特殊的视图，它们不依赖于现有数据容器，
// ⽽是能够直接⽣成元素序列。这些视图提供了创建各种序列的便捷⽅式，是函数式编程⻛格的重要⼯具

// 常⻅的⼯⼚试图：
// iota - ⽣成⼀个⽆限或有限的整数序列
// repeat - 创建⼀个重复元素视图
// empty - 创建⼀个空范围
// single - 创建包含单个元素的范围
// istream - 它允许将输⼊流（如⽂件流或标准输⼊）转换为⼀个惰性求值的范围视图

//auto fibonacci()
//{
//	// ⾃动生成无限序列的使⽤场景
//	return std::views::iota(0) | std::views::transform([](int i)
//		{
//			static int a = 0, b = 1;
//			int next = a + b;
//			a = b;
//			b = next;
//			return a;
//		});
//}
//
//void read_file_lines(const std::string& filename)
//{
//	std::ifstream file(filename);
//	if (!file)
//	{
//		std::cerr << "failed to open file\n";
//	}
//
//	// 将文件视为行的范围
//	auto lines = std::views::istream<std::string>(file);
//
//	// 处理每行的内容
//	for (const auto& line : lines) {
//		std::cout << "Line: " << line << "\n";
//	}
//}
//
//int main()
//{
//	// ⽆限序列从0开始
//	auto infinite = std::views::iota(0);
//
//	// 有限序列从1到10
//	auto finite = std::views::iota(1, 11);
//
//	// 将这里范围for遍历视图对象依次替换为上⾯的视图对象
//	for (auto e : finite)
//	{
//		std::cout << e << " ";
//	}
//	std::cout << "\n";
//
//	// 创建⼀个空范围
//	auto e = std::views::empty<int>;
//	// 创建包含单个元素的范围
//	auto s = std::views::single(42);
//	// 创建包含42个重复元素的范围
//	auto r = std::views::repeat(42, 10);
//	// 这⾥也体现了什么是惰性求职，只有我们去遍历这个范围时，才会运⾏计算⽣成具体的数列值
//	for (int i : fibonacci() | std::views::take(10)) {
//		std::cout << i << " "; // 1 1 2 3 5 8 13 21 34 55
//	} 
//	std::cout << '\n';
//	// ⽤流对象⽣成⼀个流数据范围
//	auto words = std::istringstream{ "today is yesterday’s tomorrow" };
//	for (const auto& s : std::views::istream<std::string>(words))
//		std::cout << std::quoted(s, '/') << ' ';
//	std::cout << '\n';
//	read_file_lines("range.cpp");
//
//	return 0;
//}


// 从C++20开始，Range 算法直接接受⼀个 Range 对象作为输⼊，⽽不是⼀对迭代器。⼀个 Range 是任何可以返回 begin 迭代器和 end 迭代器的对象
//int main()
//{
//	std::vector<int> nums{ 1,3,2,5,4 };
//
//	// 查找值为3的元素
//
//	// stl中的算法
//	auto it1 = std::find(nums.begin(), nums.end(), 3);
//	if (it1 != nums.end())
//		std::cout << "Found: " << *it1 << "\n";
//
//	std::sort(nums.begin(), nums.end());
//	std::for_each(nums.begin(), nums.end(), [](int& x) {x *= 2; });
//
//	// C++20中range算法
//	auto it2 = std::ranges::find(nums, 3);
//	if (it2 != nums.end()) {
//		std::cout << "Found: " << *it2 << '\n'; // 输出: Found: 3
//	}
//	std::ranges::sort(nums);
//	std::ranges::for_each(nums, [](int& x) {x *= 2;});
//
//	return 0;
//}


// Range算法投影
// 投影 是⼀个可调⽤对象，它能在算法⽐较或处理元素之前，先对元素进⾏⼀次“转换”或“提取”。
// 你可以把它想象成⼀个投影仪：算法真正“看到”的，不是原始数据本⾝，⽽是原始数据通过投影仪投射出来的那个“影像”。
// 算法所有的⽐较、排序等操作，都是基于这个“影像”来进⾏的，但最终作⽤或排序的还是原始数据
//struct Person {
//	int getAge() const { return age; }
//
//	std::string name;
//	int age;
//};
//
//int getAgeFunc(const Person& p) { return p.age; }
//
//int main()
//{
//	std::vector<Person> people = { { "Alice", 30 },{ "Bob", 25 },{ "Charlie", 35 } };
//
//	// 成员变量的投影
//	// 原理：std::invoke(&Person::age, person) 等价于 person.age
//	const auto& [name1, age1] = std::ranges::max(people, {}, &Person::age);
//	std::cout << name1 << ":" << age1 << std::endl;
//
//	// 成员函数的投影
//	// 原理：std::invoke(&Person::getAge, person) 等价于 person.getAge()
//	const auto& [name2, age2] = std::ranges::max(people, {}, &Person::getAge);
//
//	// ⾃由函数/函数指针投影
//	// 原理：std::invoke(getAge, person) 等价于 getAgeFunc(person)
//	const auto& [name3, age3] = std::ranges::max(people, {}, getAgeFunc);
//	std::cout << name3 << ":" << age3 << '\n';
//	
//	// 函数对象（如lambda）投影
//	// 原理：std::invoke(lambda, person) 等价于 lambda(person)
//	const auto& [name4, age4] = std::ranges::max(people, {}, [](const Person& p) { return p.name.size(); });
//	std::cout << name4 << ":" << age4 << '\n';
//
//	// 排序算法的使⽤也可以看到，⽤成员变量指针投影⽅便了很多。
//	// 年龄降序
//	std::ranges::sort(people, std::ranges::greater{}, &Person::age);
//	// 名字升序
//	std::ranges::sort(people, {}, &Person::name);
//
//	return 0;
//}

// 当使⽤带有投影的算法时，实际执⾏流程如下：原始元素 → 投影函数 → 投影后值 → ⽐较器⽐较 
// 
// std::invoke  是 C++17 引⼊的⼀个核⼼⼯具，它提供了统⼀的调⽤机制，可以以⼀致的⽅式调⽤各种可调⽤对象。
// 这是实现 C++20 范围算法中投影(Projection)功能的基础
// 
//template< class F, class... Args >
//constexpr std::invoke_result_t<F, Args...> invoke(F&& f, Args&&... args);
//// 当 f 是函数指针或可调⽤对象时：
//return std::forward<F>(f)(std::forward<Args>(args)...);
//// 当 f 是成员函数指针时（假设 args... 的第⼀个参数是类对象）：
//return (std::forward<Arg0>(arg0).*f)(std::forward<Args>(args)...);
//// 当 f 是成员变量指针时：
//return std::forward<Arg0>(arg0).*f;

//struct Employee
//{
//	std::string name;
//	std::string department;
//	double salary;
//};
//
//void analyze_employees(const std::vector<Employee>& employees)
//{
//	// 按部门分组统计计算平均薪资
//	std::unordered_map<std::string, std::pair<double, int>> dept_stats;
//
//	std::ranges::for_each(employees, [&](const Employee& e) {
//		auto& [sum, count] = dept_stats[e.department];
//		sum += e.salary;
//		++count;
//		});
//	auto it = dept_stats.begin();
//
//	for (auto& [department, sum_cnt] : dept_stats)
//	{
//		cout << department << ":" << sum_cnt.first / sum_cnt.second << "\n";
//	}
//	cout << "\n";
//
//	// 找出薪资最高的员工
//	const auto& [name, department, salary] = std::ranges::max(employees, {}, &Employee::salary);
//	std::cout << name << ":" << department << ":" << salary << "\n\n";
//
//	// 筛选技术部员工并加薪10%
//	auto eng_employees = employees
//		| std::views::filter([](const Employee& e) {
//		return e.department == "Engineering";
//			})
//		| std::views::transform([](Employee e) {
//		e.salary *= 1.1;
//		return e;
//			});
//
//	for (const auto& e : eng_employees)
//	{
//		std::cout << e.name << '\n';
//		std::cout << e.department << '\n';
//		std::cout << e.salary << '\n';
//	} 
//	std::cout << '\n';
//}
//
//int main()
//{
//	std::vector<Employee> v = {	
//		{ "张三", "Engineering", 10000 },
//		{ "李四", "saler", 8000 },
//		{ "王五", "Engineering", 15000 },
//		{ "赵六", "saler", 9000 },
//	};
//
//	analyze_employees(v);
//
//	return 0;
//}