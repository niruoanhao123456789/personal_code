#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <any>

using namespace std;

// std::any  是⼀个可以存储任意类型（必须是可拷⻉构造的）单个值的容器。当你从any中取出值时，你必须知道其原始类型，
// 并通过std::any_cast进⾏安全的转换。如果类型不匹配，它会抛出异常或返回空指针

// 与原始的void*不同，any会记录类型信息，并在any_cast时进⾏检查。
// 其管理着⾃⼰内部存储的对象⽣命周期（构造、拷⻉、析构），为了避免为⼩对象频繁分配堆内存，
// 许多实现会使⽤⼀个⼩缓冲区优化（SBO，Small Buffer Optimization）

// 构造和赋值
//int main()
//{
//	any a1 = 42; // 存放int
//	any a2 = 3.14;
//	any a3 = string("hello");
//	any a4 = std::pair<string, string>("hello", "world");
//
//	// 之前存的"hello"被撤销
//	a3.emplace<string>("world");
//
//	cout << sizeof(a1) << endl;
//	cout << sizeof(a4) << endl;
//
//	// 检查是否有值
//	if (a3.has_value()) {
//		cout << "has value" << endl;
//
//		// 获取类型信息
//		const type_info& typeinfo = a1.type();
//		cout << "a type: " << typeinfo.name() << endl;
//	}
//
//	return 0;
//}

// any_cast 的三种取值方式
//#include <cassert>
//void anyVector()
//{
//	string str("hello world");
//	vector<any> v = { 1.1,2,str };
//
//	for (const auto& item : v)
//	{
//		if (item.type() == typeid(int)) {
//			cout << "int: " << any_cast<int>(item) << endl;
//		}
//		else if (item.type() == typeid(double)) {
//			cout << "double: " << any_cast<double>(item) << endl;
//		}
//		else if (item.type() == typeid(string)) {
//			cout << "string: " << any_cast<string&>(item);
//		}
//		else {
//			assert(false);
//		}
//	}
//}
//
//int main()
//{
//	std::any a1 = 42; // 存放 int
//	std::any a2 = 3.14; // 存放 double
//	std::any a3 = std::string("Hello"); // 存放 std::string
//
//	// ⽅式⼀：转换为值的类型（如果类型不匹配，抛出 std::bad_any_cast）
//	try {
//		int int_value = any_cast<int>(a1);
//		cout << "Value: " << int_value << endl;
//
//		double double_value = any_cast<double>(a1); // 错误 抛出异常
//	}
//	catch (const std::bad_any_cast& e) {
//		cout << "cast failed: " << e.what() << endl;
//	}
//
//	// 方式二：转换为值和转换为值的引⽤
//	// 这⾥any_cast返回的是a3存储对象的拷⻉，要尽量避免这样使⽤
//	string str_ref1 = any_cast<string>(a3);
//	str_ref1[0]++;
//	cout << any_cast<string>(a3) << endl;
//
//	std::string& str_ref2 = std::any_cast<std::string&>(a3);
//	str_ref2[0]++;
//	std::cout << std::any_cast<std::string&>(a3) << '\n';
//
//	std::string&& str_ref3 = std::any_cast<std::string&&>(move(a3));
//	str_ref3[0]++;
//	std::cout << std::any_cast<std::string&>(a3) << '\n';
//
//	std::string str_ref4 = std::any_cast<std::string&&>(move(a3));
//	str_ref4[0]++;
//	std::cout << std::any_cast<std::string&>(a3) << '\n';
//
//	// // ⽅式三：转换为指针（如果类型不匹配，返回 nullptr，不会抛出异常）
//	if (auto ptr = any_cast<int>(&a1)) { // 传递指针，返回指针
//		cout << "Value via pointer: " << *ptr << endl;
//	}
//	else {
//		cout << "Not an int or is empty." << endl;
//	}
//
//	anyVector();
//
//	return 0;
//}

// 实现⼀个简单哈希桶，桶⻓度⼤于8存到红⿊树，桶⻓度⼩于等于8存到链表，我们可以直接将上⾯的variant版本拷⻉出来尝试改成any版本
//#include <list>
//#include <set>
//template<class K,size_t len = 8>
//class HashTable
//{
//public:
//	HashTable()
//		:_tables(10,std::list<K>())
//	{
//	}
//
//	void Insrt(const K& key)
//	{
//		size_t hashi = key % _table.size();
//
//		auto listInsert = [this, &key, hashi](list<K>& lt){
//				if (lt.size() < len)
//				{
//					lt.push_back(key);
//				}
//				else
//				{
//					set<K> s(lt.begin(), lt.end());
//					s.insert(key);
//					_tables[hashi] = move(s);
//				}
//			};
//
//		auto setInsrt = [&key](set<K>& s) {
//			s.insert(key);
//			};
//
//		if (auto ptr = any_cast<list<K>>(&_tables[hashi]))
//		{
//			listInsert(*ptr);
//		}
//		else if (auto ptr = any_cast<set<K>>(&_tables[hashi]))
//		{
//			setInsrt(*ptr);
//		}
//		else
//		{
//			assert(false);
//		}
//	}
//
//	bool Find(const K& key)
//	{
//		// 链表查找
//		auto listFind = [&key](std::list<K>& lt) ->bool
//			{
//				return std::find(lt.begin(), lt.end(), key) != lt.end();
//			};
//		// 红⿊树查找
//		auto setFind = [&key](std::set<K>& s) ->bool
//			{
//				return s.count(key);
//			};
//		if (auto ptr = any_cast<std::list<K>>(&_tables[hashi]))
//		{
//			return listFind(*ptr);
//		} e
//			lse if (auto ptr = any_cast<std::set<K>>(&_tables[hashi]))
//		{
//			return setFind(*ptr);
//		} e
//			lse
//		{
//		assert(false);
//		return false;
//		}
//	}
//
//private:
//	std::vector<std::any> _tables;
//};

// std::any和std::variant 对比
// 功能⻆度：都是⽤于存储多种不同类型的类型安全的单值容器
// 使⽤⻆度：std::variant 编译时已知所有可能类型， std::any 运⾏时才知具体类型
//			 都可以在构造初始化或者赋值时直接给值，底层⾃动存储管理
//			 std::any通过std::any_cast转换访问，更简单⼀些。std::variant 通过 std::get和std::visit 访问器访问
// 底层⻆度： std::variant 直接存储在对象中，std::any⼩对象存储在对象中，⼤对象存储到堆上，所以 std::any 存储管理对象的成本要⾼⼀些
// std::variant使⽤ std::visit访问通常被编译器优化为⼀个⾼效的跳转表。⽽std::any访问需要运⾏时类型查询或尝试转换

// ⼀般除⾮可能存储的类型很多或者⽆法确认需要存储的类型，否则优先建议使⽤ std::variant