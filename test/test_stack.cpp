#include <stack.h>
#include <gtest.h>
#include <string>


TEST(TDynamicStack, can_create_stack) {
    ASSERT_NO_THROW(TDynamicStack<int> s);
}


TEST(TDynamicStack, can_add_element) {
	TDynamicStack<std::string> s;

	s.Push("str1");
	s.Push("str2");
	s.Push("str3");

	bool flag3 = s.At() == "str3";
	s.Pop();
	bool flag2 = s.At() == "str2";
	s.Pop();
	bool flag1 = s.At() == "str1";

	EXPECT_TRUE((flag1 && flag2 && flag3));
}


TEST(TDynamicStack, can_get_element) {
	TDynamicStack<std::string> s;

	s.Push("str1");
	s.Push("str2");
	s.Push("str3");


	bool flag = s.At() == "str3";

	EXPECT_TRUE(flag);
}


TEST(TDynamicStack, can_clear) {
	TDynamicStack<std::string> s;

	s.Push("str1");
	s.Push("str2");
	s.Push("str3");

	s.Clear();

	EXPECT_EQ(s.size(), 0);
}


TEST(TDynamicStack, can_add_to_full) {
	TDynamicStack<std::string> s;

	s.Push("str1");  // mem_size = 1
	EXPECT_NO_THROW(s.Push("str2")); // mem_size = 2 (стек был полон)
	EXPECT_NO_THROW(s.Push("str3")); // mem_size = 4 (стек был полон)
	s.Push("str4");  // mem_size = 4
	EXPECT_NO_THROW(s.Push("str5")); // mem_size = 8 (стек был полон)
}
