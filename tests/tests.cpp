#include <gtest/gtest.h>
#include "thirteen.h"

TEST(test_01, DefaultConstructor) {
    Thirteen t;
    testing::internal::CaptureStdout();
    t.print(std::cout);
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "0");
}

TEST(test_02, SizeConstructor) {
    Thirteen t(3, '5');
    testing::internal::CaptureStdout();
    t.print(std::cout);
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "555");
}

TEST(test_03, InitializerListConstructor) {
    Thirteen t({'1', 'A', '2'});
    testing::internal::CaptureStdout();
    t.print(std::cout);
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "1A2");
}

TEST(test_04, StringConstructor) {
    Thirteen t("1B3");
    testing::internal::CaptureStdout();
    t.print(std::cout);
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "1B3");
}

TEST(test_05, StringConstructorInvalid) {
    EXPECT_THROW(Thirteen("1X2"), std::invalid_argument);
}

TEST(test_06, CopyConstructor) {
    Thirteen t1("123");
    Thirteen t2(t1);
    testing::internal::CaptureStdout();
    t2.print(std::cout);
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "123");
}

TEST(test_07, MoveConstructor) {
    Thirteen t1("123");
    Thirteen t2(std::move(t1));
    testing::internal::CaptureStdout();
    t2.print(std::cout);
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "123");
}

TEST(test_08, AddMethod) {
    Thirteen t1("12");
    Thirteen t2("34");
    Thirteen result = t1.add(t2);
    testing::internal::CaptureStdout();
    result.print(std::cout);
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "46");
}

TEST(test_09, AddMethodWithCarry) {
    Thirteen t1("C");
    Thirteen t2("1");
    Thirteen result = t1.add(t2);
    testing::internal::CaptureStdout();
    result.print(std::cout);
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "10");
}

TEST(test_10, RemoveMethod) {
    Thirteen t1("46");
    Thirteen t2("34");
    Thirteen result = t1.remove(t2);
    testing::internal::CaptureStdout();
    result.print(std::cout);
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "12");
}

TEST(test_11, RemoveMethodEqual) {
    Thirteen t1("123");
    Thirteen t2("123");
    Thirteen result = t1.remove(t2);
    testing::internal::CaptureStdout();
    result.print(std::cout);
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "0");
}

TEST(test_12, RemoveMethodThrows) {
    Thirteen t1("1");
    Thirteen t2("2");
    EXPECT_THROW(t1.remove(t2), std::underflow_error);
}

TEST(test_13, RemoveMethodWithBorrow) {
    Thirteen t1("1A");  
    Thirteen t2("B");   
    Thirteen result = t1.remove(t2);
    testing::internal::CaptureStdout();
    result.print(std::cout);
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "C");  
}

TEST(test_14, EqualsMethod) {
    Thirteen t1("123");
    Thirteen t2("123");
    Thirteen t3("124");
    EXPECT_TRUE(t1.equals(t2));
    EXPECT_FALSE(t1.equals(t3));
}

TEST(test_15, GreaterMethod) {
    Thirteen t1("124");
    Thirteen t2("123");
    Thirteen t3("125");
    EXPECT_TRUE(t1.greater(t2));
    EXPECT_FALSE(t2.greater(t1));
    EXPECT_FALSE(t1.greater(t3));
}

TEST(test_16, LessMethod) {
    Thirteen t1("122");
    Thirteen t2("123");
    Thirteen t3("122");
    EXPECT_TRUE(t1.less(t2));
    EXPECT_FALSE(t2.less(t1));
    EXPECT_FALSE(t1.less(t3));
}

TEST(test_17, PrintMethod) {
    Thirteen t("ABC");
    testing::internal::CaptureStdout();
    t.print(std::cout);
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "ABC");
}

TEST(test_18, ComplexAddition) {
    Thirteen t1("A1B");
    Thirteen t2("2C3");
    Thirteen result = t1.add(t2);
    testing::internal::CaptureStdout();
    result.print(std::cout);
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "1011");
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}