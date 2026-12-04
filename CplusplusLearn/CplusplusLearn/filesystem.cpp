#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <filesystem>
#include <chrono>

using namespace std;
namespace fs = std::filesystem;

// // 文件系统库 std::filesystem
// 文件系统库相关的内容都在 std::filesystem 命名空间下面,可以使⽤类似 namespace fs = std::filesystem 的方式，定义⼀下命名空间的别名使⽤起来方便一点

// 路径相关 
// path  对象不是字符串，但它可以与字符串⽆缝转换，并提供了丰富的成员函数来分解和检查路径
//int main()
//{
//	// 路径构造
//	fs::path p1 = "/user/local/bin";        // 从字符串隐式构造
//	fs::path p2 = "C:\\Windows\\System32";  // Windows 路径
//	fs::path p3 = R"(C:\Windows\System32)"; // 使⽤原始字符串字⾯量避免转义
//	fs::path p4 = fs::current_path();		// 获取当前工作目录路径
//
//	return 0;
//}


// 分解路径
//int main()
//{
//	fs::path p = R"(C:\Windows\System32\test.cpp)"; // 使⽤原始字符串字⾯量避免转义
//	cout << p << endl;
//	cout << p.root_name() << endl;			// 根名称 (如 "C:")（在POSIX上通常为空
//	cout << p.root_directory() << endl;		// 根⽬录 (如 "\\") （在POSIX上通常为/）
//	cout << p.root_path() << endl;			// 根路径 (如 "C:\\")（在POSIX上通常为/）
//	cout << p.relative_path() << endl;		// 相对路径部分
//	cout << p.parent_path() << endl;		// 父路径
//	cout << p.filename() << endl;			// 文件名部分
//	cout << p.stem() << endl;				// 不带扩展名的文件名
//	cout << p.extension() << endl;			// 拓展名
//
//	return 0;
//}

// 修改路径
//int main()
//{
//	fs::path p = "temp";
//
//	// 使⽤ /= 运算符追加路径，⾃动处理分隔符
//	// p 现在为 "temp/subdir/file.log" (POSIX) 或 "temp\\subdir\\file.log" (Windows)
//	p /= "subdir";
//	p /= "file.log";
//	std::cout << p << std::endl;
//	// 替换最后的⽂件名部分
//	// p 现在为 "temp/subdir/data.json"
//	p.replace_filename("data.json");
//	std::cout << p << std::endl;
//	// 移除最后的⽂件名部分
//	// p 现在为 "temp/subdir/"
//	p.remove_filename();
//	std::cout << p << std::endl;
//
//	return 0;
//}

// 路径检查与转换
//int main()
//{
//	fs::path p = R"(C:\User\Public\Documents)";
//
//	// 检查是绝对路径还是相对路径
//	if (p.is_absolute())
//		cout << "is absolute" << endl;
//	else if (p.is_relative())
//		cout << "is relatove" << endl;
//
//	// 有没有条⽬名称和根路径
//	if (p.has_filename())
//		std::cout << "has_filename" << '\n';
//	if (p.has_root_path())
//		std::cout << "has_root_path" << '\n';
//
//	// 路径转换为字符串
//	std::string str = p.string(); // 转换为平台依赖的字符串格式
//	std::wstring wstr = p.wstring(); // 转换为宽字符版本
//	std::u8string u8str = p.u8string(); // 转换为UTF8版本
//
//	return 0;
//}


// 文件和目录相关 
// fs::status(path); // 获取⽂件状态
// fs::is_directory(path); // 是否为⽬录
// fs::is_regular_file(path); // 是否为普通⽂件
// fs::is_symlink(path); // 是否为符号链接
// fs::is_empty(path); // 是否为空(⽂件或⽬录)
// fs::exists(path); // 是否存在
// fs::file_size(path); // 获取⽂件⼤⼩
// auto ftime = fs::last_write_time(path); // 获取最后修改时间
// fs::last_write_time(path, new_time); // 设置最后修改时间

//int main()
//{
//	fs::path p = "filesystem.cpp";
//
//	// 检查文件是否存在
//	if (fs::exists(p)) {
//		cout << "File exist!" << endl;
//	
//		// 检查是否普通文件还是目录
//		if (fs::is_regular_file(p))
//		{
//			std::cout << "It's a regular file.\n";
//			std::cout << "File size: " << fs::file_size(p) << " bytes\n";
//		}
//		else if (fs::is_directory(p)) {
//			std::cout << "It is a directory" << endl;
//		}
//
//		// 获取最后修改时间
//		auto ftime = fs::last_write_time(p);
//
//		using namespace std::chrono_literals;
//		// 修改⽂件的最后修改时间到1⼩时以后
//		std::filesystem::last_write_time(p, ftime + 1h);
//	}
//	else
//	{
//		cout << "File does not exist" << endl;
//	}
//
//	return 0;
//}

// 文件或目录权限

// 创建和删除
//fs::create_directory(path); // 创建⽬录
//fs::create_directories(path); // 递归创建⽬录
//fs::create_symlink(target, link); // 创建符号链接
//fs::create_hard_link(target, link); // 创建硬链接
//fs::remove(path); // 删除⽂件或空⽬录
//fs::remove_all(path); // 递归删除所有内容(谨慎使⽤)
//// 拷⻉、重命名、移动
//fs::copy(from, to); // 复制⽂件/⽬录
//fs::copy_file(from, to); // 复制⽂件内容
//fs::rename(old, new); // 重命名
//fs::rename(old, new_dir / newname); // 移动
//
//int main()
//{
//	try
//	{
//		fs::path p1 = fs::current_path() / "Test.cpp";
//		cout << fs::exists(p1) << endl;
//		cout << fs::file_size(p1) << endl;
//
//		// fs::path p2 = "xx"; // 相对路径
//		fs::path p2 = fs::current_path() / "xx"; // 绝对路径
//		// 创建⽬录如果⽬录存在不会报错
//		// 创建单层⽬录，如果是多层，则会抛异常
//		fs::create_directories(p2);	// 创建目录
//		// 创建多层目录
//		fs::path p3 = p2 / R"(1\2\3)";
//		fs::create_directories(p3); // 递归创建目录
//
//		// copy_file复制文件内容到⼀个新文件，默认情况下⽂件存在会报错
//		// 需要使用待选项的控制
//		fs::path p4 = p2 / "inset.cpp";
//		std::ofstream ofs(p4);
//		ofs.close();
//		//fs::copy_file(p1, p4); // 抛异常
//		fs::copy_file(p1, p4, fs::copy_options::overwrite_existing);
//		// 重命名⽂件 inset.cpp为xx.cpp
//		fs::rename(p4, p2 / "xx.cpp");
//		// 移动⽂件，从xx下⾯移动到当前⽬录下⾯
//		fs::rename(p2 / "xx.cpp", "xx.cpp");
//		// 复制⽬录 -- 默认⾏为（仅复制⽂件，不递归⽬录，不覆盖现有⽂件）
//		fs::copy(p2, "xx_copy");
//		// 递归复制所有文件和子目录
//		fs::copy(p2, "xx_copy", fs::copy_options::recursive |
//		fs::copy_options::overwrite_existing);
//		// 如果没有这个⽬录也不会报错
//		fs::remove(p3);
//		// 删除⽂件或空⽬录
//		fs::remove_all(fs::current_path() / "xx_copy"); // 递归删除所有内容
//		//fs::remove_all(fs::current_path() / "xx_copy");
//	}
//	catch (const std::exception& e)
//	{
//		cout << e.what() << endl;
//	}
//
//	return 0;
//}

// 目录遍历
// 范围for的⽅式遍历
// ⾮递归遍历
//for (const auto& entry : fs::directory_iterator(dir_path)) {
//} 
//// 递归遍历
//for (const auto& entry : fs::recursive_directory_iterator(dir_path)) {
//} 
//// 带选项的遍历
//auto options = fs::directory_options::skip_permission_denied;
//for (const auto& entry : fs::recursive_directory_iterator(dir_path, options)) {
//	// 跳过⽆权限的⽬录
//}
// 
//int main()
//{
//	try
//	{
//		fs::path p1 = fs::current_path().parent_path();
//		// 范围for实现，非递归遍历，只遍历读取当前⽬录下的内容
//		for (const auto& entry : fs::directory_iterator(p1)) {
//			std::cout << " " << entry.path().filename() << " - "
//				<< (entry.is_directory() ? "⽬录" : "⽂件") << "\n";
//		} 
//		std::cout << '\n';
//		// 范围for实现，递归遍历
//		for (const auto& entry :
//			fs::recursive_directory_iterator(fs::current_path() / "Debug")) {
//			std::cout << " " << entry.path().filename() << " - "
//				<< (entry.is_directory() ? "⽬录" : "⽂件") << "\n";
//			if (entry.is_regular_file()) {
//				std::cout << " ⼤⼩: " << entry.file_size() << "字节\n";
//			}
//		}
//		// 直接使⽤迭代器实现遍历，下⾯的范围for本质是转换为这个访问
//		/* fs::path p1 = fs::current_path().parent_path();
//		auto dit = fs::directory_iterator(p1);
//		auto it = begin(dit);
//		while (it != end(dit)) {
//		fs::directory_entry entry = *it;
//		std::cout << " " << entry.path().filename() << " - "
//		<< (entry.is_directory() ? "⽬录" : "⽂件") << "\n";
//		++it;
//		} 
//		std::cout << '\n';*/
//		
//		auto it = fs::directory_iterator(p1);
//		auto end = fs::directory_iterator{};
//		while (it != end) {
//			fs::directory_entry entry = *it;
//			std::cout << " " << entry.path().filename() << " - "
//				<< (entry.is_directory() ? "⽬录" : "⽂件") << "\n";
//			++it;
//		} 
//		std::cout << '\n';
//	} 
//	catch(const std::exception& e)
//	{
//		std::cout << e.what() << '\n';
//	}
//
//	return 0;
//}

// 错误处理
//int main()
//{
//	// 异常的⽅式
//	try {
//		fs::path p = "nonexistent.txt";
//		auto size = fs::file_size(p); // 可能抛出异常
//		std::cout << "⽂件⼤⼩: " << size << std::endl;
//	} 
//	catch(const fs::filesystem_error & ex) {
//		std::cout
//			<< "what(): " << ex.what() << '\n'
//			<< "path1(): " << ex.path1() << '\n'
//			<< "path2(): " << ex.path2() << '\n';
//	} 
//	// 错误码⽅式
//	std::error_code ec;
//	fs::path p = "nonexistent.txt";
//	auto size = fs::file_size(p, ec);
//	if (ec) {
//		std::cout << "错误代码: " << ec.value() << std::endl;
//		std::cout << "错误信息: " << ec.message() << std::endl;
//		std::cout << "错误类别: " << ec.category().name() << std::endl;
//	} 
//	else{
//		std::cout << "⽂件⼤⼩: " << size << std::endl;
//	}
//
//	return 0;
//}