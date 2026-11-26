#include <testpp/testpp.hpp>
#include "../include/internal/check_type.hpp"

TEST(getNextAs, BOOL) {
    std::optional<bool> val = scanpp::internal::getNextAs<bool>("true");
    ASSERT_TRUE(val.has_value());
    ASSERT_TRUE(*val);

    val = scanpp::internal::getNextAs<bool>("TRUE");
    ASSERT_TRUE(val.has_value());
    ASSERT_TRUE(*val);

    val = scanpp::internal::getNextAs<bool>("TrUe");
    ASSERT_TRUE(val.has_value());
    ASSERT_TRUE(*val);

    val = scanpp::internal::getNextAs<bool>("tRuE");
    ASSERT_TRUE(val.has_value());
    ASSERT_TRUE(*val);

    val = scanpp::internal::getNextAs<bool>("false");
    ASSERT_TRUE(val.has_value());
    ASSERT_FALSE(*val);

    val = scanpp::internal::getNextAs<bool>("FALSE");
    ASSERT_TRUE(val.has_value());
    ASSERT_FALSE(*val);

    val = scanpp::internal::getNextAs<bool>("fAlSe");
    ASSERT_TRUE(val.has_value());
    ASSERT_FALSE(*val);

    val = scanpp::internal::getNextAs<bool>("FaLsE");
    ASSERT_TRUE(val.has_value());
    ASSERT_FALSE(*val);

    val = scanpp::internal::getNextAs<bool>("1");
    ASSERT_TRUE(val.has_value());
    ASSERT_TRUE(*val);

    val = scanpp::internal::getNextAs<bool>("183951327");
    ASSERT_TRUE(val.has_value());
    ASSERT_TRUE(*val);

    val = scanpp::internal::getNextAs<bool>("0");
    ASSERT_TRUE(val.has_value());
    ASSERT_FALSE(*val);
}

//On my machine (M1 Macbook Air), int is a signed 32 bit type 
TEST(getNextAs, INT) {
    ASSERT_EQ(scanpp::internal::getNextAs<int>("-2147483648"), -2'147'483'648);
    ASSERT_EQ(scanpp::internal::getNextAs<int>("2147483647"), 2'147'483'647);

    ASSERT_EQ(scanpp::internal::getNextAs<int>("-2147483649"), std::nullopt);
    ASSERT_EQ(scanpp::internal::getNextAs<int>("2147483648"), std::nullopt);

    ASSERT_EQ(scanpp::internal::getNextAs<int>("5"), 5);
    ASSERT_EQ(scanpp::internal::getNextAs<int>("-1000"), -1000);
}

TEST(getNextAs, INT8_T) {
    ASSERT_EQ(scanpp::internal::getNextAs<int8_t>("-128"), -128);
    ASSERT_EQ(scanpp::internal::getNextAs<int8_t>("127"), 127);

    ASSERT_EQ(scanpp::internal::getNextAs<int8_t>("-2147483649"), std::nullopt);
    ASSERT_EQ(scanpp::internal::getNextAs<int8_t>("2147483648"), std::nullopt);

    ASSERT_EQ(scanpp::internal::getNextAs<int8_t>("51"), 51);
    ASSERT_EQ(scanpp::internal::getNextAs<int8_t>("-60"), -60);
}

TEST(getNextAs, INT16_T) {
    ASSERT_EQ(scanpp::internal::getNextAs<int16_t>("-32768"), -32768);
    ASSERT_EQ(scanpp::internal::getNextAs<int16_t>("32767"), 32767);

    ASSERT_EQ(scanpp::internal::getNextAs<int16_t>("-2147483649"), std::nullopt);
    ASSERT_EQ(scanpp::internal::getNextAs<int16_t>("2147483648"), std::nullopt);

    ASSERT_EQ(scanpp::internal::getNextAs<int16_t>("-16237"), -16237);
    ASSERT_EQ(scanpp::internal::getNextAs<int16_t>("10532"), 10532);
}

TEST(getNextAs, INT32_T) {
    ASSERT_EQ(scanpp::internal::getNextAs<int32_t>("-2147483648"), -2'147'483'648);
    ASSERT_EQ(scanpp::internal::getNextAs<int32_t>("2147483647"), 2'147'483'647);

    ASSERT_EQ(scanpp::internal::getNextAs<int32_t>("-2147483649"), std::nullopt);
    ASSERT_EQ(scanpp::internal::getNextAs<int32_t>("2147483648"), std::nullopt);

    ASSERT_EQ(scanpp::internal::getNextAs<int32_t>("5"), 5);
    ASSERT_EQ(scanpp::internal::getNextAs<int32_t>("-1000"), -1000);
}

TEST(getNextAs, INT64_T) {
    ASSERT_EQ(scanpp::internal::getNextAs<int64_t>("-9223372036854775808"), LONG_MIN); 
    ASSERT_EQ(scanpp::internal::getNextAs<int64_t>("9223372036854775807"), LONG_MAX); 

    ASSERT_EQ(scanpp::internal::getNextAs<int64_t>("-9223372036854775809"), std::nullopt);
    ASSERT_EQ(scanpp::internal::getNextAs<int64_t>("9223372036854775808"), std::nullopt);

    ASSERT_EQ(scanpp::internal::getNextAs<int64_t>("3413495834151324"), static_cast<int64_t>(3'413'495'834'151'324LL));
    ASSERT_EQ(scanpp::internal::getNextAs<int64_t>("-31958712359098523"), static_cast<int64_t>(-31'958'712'359'098'523LL));
}

TEST(getNextAs, UINT) {
    ASSERT_EQ(scanpp::internal::getNextAs<uint>("4294967295"), 4'294'967'295);
    ASSERT_EQ(scanpp::internal::getNextAs<uint>("4294967296"), std::nullopt);
    ASSERT_EQ(scanpp::internal::getNextAs<uint>("-1"), std::nullopt);
}

TEST(getNextAs, UINT8_T) {
    ASSERT_EQ(scanpp::internal::getNextAs<uint8_t>("255"), 255);
    ASSERT_EQ(scanpp::internal::getNextAs<uint8_t>("256"), std::nullopt);
    ASSERT_EQ(scanpp::internal::getNextAs<uint8_t>("-1"), std::nullopt);
}

TEST(getNextAs, UINT16_T) {
    ASSERT_EQ(scanpp::internal::getNextAs<uint16_t>("65535"), 65'535);
    ASSERT_EQ(scanpp::internal::getNextAs<uint16_t>("65536"), std::nullopt);
    ASSERT_EQ(scanpp::internal::getNextAs<uint16_t>("-1"), std::nullopt);
}

TEST(getNextAs, UINT32_T) {
    ASSERT_EQ(scanpp::internal::getNextAs<uint32_t>("4294967295"), 4'294'967'295);
    ASSERT_EQ(scanpp::internal::getNextAs<uint32_t>("4294967296"), std::nullopt);
    ASSERT_EQ(scanpp::internal::getNextAs<uint32_t>("-1"), std::nullopt);
}

TEST(getNextAs, UINT64_T) {
    ASSERT_EQ(scanpp::internal::getNextAs<uint64_t>("18446744073709551615"), UINT64_MAX);
    ASSERT_EQ(scanpp::internal::getNextAs<uint64_t>("18446744073709551616"), std::nullopt);
    ASSERT_EQ(scanpp::internal::getNextAs<uint64_t>("-1"), std::nullopt);
}

TEST(getNextAs, SHORT) {
    ASSERT_EQ(scanpp::internal::getNextAs<short>("32767"), 32'767);
    ASSERT_EQ(scanpp::internal::getNextAs<short>("-32768"), -32'768);

    ASSERT_EQ(scanpp::internal::getNextAs<short>("32768"), std::nullopt);
    ASSERT_EQ(scanpp::internal::getNextAs<short>("-32769"), std::nullopt);
}

TEST(getNextAs, USHORT) {
    ASSERT_EQ(scanpp::internal::getNextAs<unsigned short>("65535"), 65'535);
    ASSERT_EQ(scanpp::internal::getNextAs<unsigned short>("65536"), std::nullopt);
    ASSERT_EQ(scanpp::internal::getNextAs<short>("-32769"), std::nullopt);
}

TEST(getNextAs, CHAR) {
    ASSERT_EQ(scanpp::internal::getNextAs<char>("127"), 127);
    ASSERT_EQ(scanpp::internal::getNextAs<char>("-128"), -128);

    ASSERT_EQ(scanpp::internal::getNextAs<char>("128"), std::nullopt);
    ASSERT_EQ(scanpp::internal::getNextAs<char>("-129"), std::nullopt);
}

TEST(getNextAs, UCHAR) {
    ASSERT_EQ(scanpp::internal::getNextAs<unsigned char>("127"), 127);
    ASSERT_EQ(scanpp::internal::getNextAs<unsigned char>("255"), 255);

    ASSERT_EQ(scanpp::internal::getNextAs<unsigned char>("256"), std::nullopt);
    ASSERT_EQ(scanpp::internal::getNextAs<unsigned char>("-1"), std::nullopt);
}

TEST(getNextAs, LONG) {
    ASSERT_EQ(scanpp::internal::getNextAs<long>("-9223372036854775808"), LONG_MIN); 
    ASSERT_EQ(scanpp::internal::getNextAs<long>("9223372036854775807"), LONG_MAX); 

    ASSERT_EQ(scanpp::internal::getNextAs<long>("-9223372036854775809"), std::nullopt);
    ASSERT_EQ(scanpp::internal::getNextAs<long>("9223372036854775808"), std::nullopt);

    ASSERT_EQ(scanpp::internal::getNextAs<long>("3413495834151324"), static_cast<long>(3'413'495'834'151'324LL));
    ASSERT_EQ(scanpp::internal::getNextAs<long>("-31958712359098523"), static_cast<long>(-31'958'712'359'098'523LL));
}

TEST(getNextAs, ULONG) {
    ASSERT_EQ(scanpp::internal::getNextAs<uint64_t>("18446744073709551615"), ULONG_MAX);
    ASSERT_EQ(scanpp::internal::getNextAs<uint64_t>("18446744073709551616"), std::nullopt);
    ASSERT_EQ(scanpp::internal::getNextAs<uint64_t>("-1"), std::nullopt);
}

TEST(getNextAs, LONGLONG) {
    ASSERT_EQ(scanpp::internal::getNextAs<long long>("-9223372036854775808"), LLONG_MIN); 
    ASSERT_EQ(scanpp::internal::getNextAs<long long>("9223372036854775807"), LLONG_MAX); 

    ASSERT_EQ(scanpp::internal::getNextAs<long long>("-9223372036854775809"), std::nullopt);
    ASSERT_EQ(scanpp::internal::getNextAs<long long>("9223372036854775808"), std::nullopt);

    ASSERT_EQ(scanpp::internal::getNextAs<long long>("3413495834151324"), static_cast<long>(3'413'495'834'151'324LL));
    ASSERT_EQ(scanpp::internal::getNextAs<long long>("-31958712359098523"), static_cast<long>(-31'958'712'359'098'523LL));
}

TEST(getNextAs, ULONGLONG) {
    ASSERT_EQ(scanpp::internal::getNextAs<unsigned long long>("18446744073709551615"), ULLONG_MAX);
    ASSERT_EQ(scanpp::internal::getNextAs<unsigned long long>("18446744073709551616"), std::nullopt);
    ASSERT_EQ(scanpp::internal::getNextAs<unsigned long long>("-1"), std::nullopt);
}

TEST(getNextAs, FLOAT) {
    ASSERT_REL_NEAR(*scanpp::internal::getNextAs<float>("235.295"), 235.295, 0.000001);
    ASSERT_REL_NEAR(*scanpp::internal::getNextAs<float>("4033.084"), 4033.084, 0.000001);
    ASSERT_REL_NEAR(*scanpp::internal::getNextAs<float>("34.93469"), 34.93469, 0.000001);
    ASSERT_REL_NEAR(*scanpp::internal::getNextAs<float>("5.88404"), 5.88404, 0.000001);
    ASSERT_REL_NEAR(*scanpp::internal::getNextAs<float>("0.817427"), 0.817427, 0.000001);
}

TEST(getNextAs, DOUBLE) {
    ASSERT_REL_NEAR(*scanpp::internal::getNextAs<double>("9.2287681742749"), 9.2287681742749, 0.000001);
    ASSERT_REL_NEAR(*scanpp::internal::getNextAs<double>("484705.88404289"), 484705.88404289, 0.000001);
    ASSERT_REL_NEAR(*scanpp::internal::getNextAs<double>("3474.1193464539"), 3474.1193464539, 0.000001);
    ASSERT_REL_NEAR(*scanpp::internal::getNextAs<double>("428.0330844777"), 428.0330844777, 0.000001);
    ASSERT_REL_NEAR(*scanpp::internal::getNextAs<double>(".24234521961549"), .24234521961549, 0.000001);
}

TEST(getNextAs, LONGDOUBLE) {
    ASSERT_REL_NEAR(*scanpp::internal::getNextAs<long double>("9.2287681742749"), 9.2287681742749, 0.000001);
    ASSERT_REL_NEAR(*scanpp::internal::getNextAs<long double>("484705.88404289"), 484705.88404289, 0.000001);
    ASSERT_REL_NEAR(*scanpp::internal::getNextAs<long double>("3474.1193464539"), 3474.1193464539, 0.000001);
    ASSERT_REL_NEAR(*scanpp::internal::getNextAs<long double>("428.0330844777"), 428.0330844777, 0.000001);
    ASSERT_REL_NEAR(*scanpp::internal::getNextAs<long double>(".24234521961549"), .24234521961549, 0.000001);
}