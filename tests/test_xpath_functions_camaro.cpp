#ifndef PUGIXML_NO_XPATH

#include "test.hpp"

#include <string>

using namespace pugi;

// The same string in UTF-8 and in UTF-16/32
#ifdef PUGIXML_WCHAR_MODE
#	define UNICODE(utf8, wide) L##wide
#else
#	define UNICODE(utf8, wide) utf8
#endif

#define A_GRAVE UNICODE("\xc3\xa0", "\x00e0")
#define A_GRAVE_UPPER UNICODE("\xc3\x80", "\x00c0")
#define D_STROKE UNICODE("\xc4\x91", "\x0111")
#define D_STROKE_UPPER UNICODE("\xc4\x90", "\x0110")
#define A_BREVE_TILDE UNICODE("\xe1\xba\xb5", "\x1eb5")
#define A_BREVE_TILDE_UPPER UNICODE("\xe1\xba\xb4", "\x1eb4")
#define EMOJI UNICODE("\xf0\x9f\x98\x80", "\U0001f600")

TEST_XML(xpath_function_case, "<node>hello wORLd</node>")
{
	xml_node n = doc.child(STR("node"));

    // x-case functions with 0 arguments
    CHECK_XPATH_FAIL(STR("upper-case()"));
    CHECK_XPATH_FAIL(STR("lower-case()"));
    CHECK_XPATH_FAIL(STR("title-case()"));
    CHECK_XPATH_FAIL(STR("camel-case()"));
    CHECK_XPATH_FAIL(STR("snake-case()"));

    // x-case functions with 1 arguments
	CHECK_XPATH_STRING(n, STR("upper-case(.)"), STR("HELLO WORLD"));
	CHECK_XPATH_STRING(n, STR("lower-case(.)"), STR("hello world"));
    CHECK_XPATH_STRING(n, STR("title-case(.)"), STR("Hello World"));
    CHECK_XPATH_STRING(n, STR("camel-case(.)"), STR("helloWorld"));
    CHECK_XPATH_STRING(n, STR("snake-case(.)"), STR("hello_world"));
}

TEST_XML(xpath_function_string_join, "<nodes><node>node 1</node><node>node 2</node></nodes>")
{
	xml_node n = doc.child(STR("nodes"));

    // string-join functions with 0 arguments
    CHECK_XPATH_FAIL(STR("string-join()"));

    // string-join functions with 1 arguments
	CHECK_XPATH_STRING(n, STR("string-join(node)"), STR("node 1node 2"));
}

TEST_XML(xpath_function_raw, "<nodes><node>1</node><node>2</node></nodes>")
{
    // string-join functions with 0 arguments
    CHECK_XPATH_STRING(doc, STR("raw()"), STR("<nodes>\n\t<node>1</node>\n\t<node>2</node>\n</nodes>\n"));

    // string-join functions with 1 arguments
	CHECK_XPATH_STRING(doc, STR("raw(nodes)"), STR("<nodes>\n\t<node>1</node>\n\t<node>2</node>\n</nodes>\n"));
    CHECK_XPATH_STRING(doc, STR("raw(//node)"), STR("<node>1</node>\n"));
}

TEST(xpath_function_case_unicode)
{
	xml_node c;

	// a word that starts with a letter of each size
	#define LOWER D_STROKE A_GRAVE STR(" n") A_BREVE_TILDE STR("ng")
	#define UPPER D_STROKE_UPPER A_GRAVE_UPPER STR(" N") A_BREVE_TILDE_UPPER STR("NG")

	CHECK_XPATH_STRING(c, STR("upper-case('") LOWER STR("')"), UPPER);
	CHECK_XPATH_STRING(c, STR("lower-case('") UPPER STR("')"), LOWER);
	CHECK_XPATH_STRING(c, STR("title-case('") UPPER STR("')"), D_STROKE_UPPER A_GRAVE STR(" N") A_BREVE_TILDE STR("ng"));
	CHECK_XPATH_STRING(c, STR("camel-case('") UPPER STR(" 2!')"), D_STROKE A_GRAVE STR("N") A_BREVE_TILDE STR("ng"));
	CHECK_XPATH_STRING(c, STR("snake-case('") UPPER STR("!')"), D_STROKE A_GRAVE STR("_n") A_BREVE_TILDE STR("ng"));

	#undef LOWER
	#undef UPPER

	// the result can be longer or shorter than the source
	CHECK_XPATH_STRING(c, STR("lower-case('a") UNICODE("\xc8\xba", "\x023a") STR("')"), STR("a") UNICODE("\xe2\xb1\xa5", "\x2c65"));
	CHECK_XPATH_STRING(c, STR("upper-case('") UNICODE("\xc4\xb1", "\x0131") STR("a')"), STR("IA"));

	// characters outside of the basic multilingual plane
	CHECK_XPATH_STRING(c, STR("upper-case('") UNICODE("\xf0\x90\x90\xa8", "\U00010428") STR("')"), UNICODE("\xf0\x90\x90\x80", "\U00010400"));

	// characters without a one-to-one mapping
	CHECK_XPATH_STRING(c, STR("upper-case('") UNICODE("\xc3\x9f", "\x00df") EMOJI STR("')"), UNICODE("\xc3\x9f", "\x00df") EMOJI);
}

TEST(xpath_function_case_repeated)
{
	xml_node c;

	// evaluating an expression does not affect the next one
	CHECK_XPATH_STRING(c, STR("camel-case('hello ')"), STR("hello"));
	CHECK_XPATH_STRING(c, STR("camel-case('world')"), STR("world"));
	CHECK_XPATH_STRING(c, STR("title-case('a-')"), STR("A-"));
	CHECK_XPATH_STRING(c, STR("title-case('b')"), STR("B"));
}

TEST(xpath_function_string_unicode)
{
	xml_node c;

	#define TEXT A_GRAVE STR("b") EMOJI A_BREVE_TILDE

	CHECK_XPATH_NUMBER(c, STR("string-length('") TEXT STR("')"), 4);

	CHECK_XPATH_STRING(c, STR("substring('") TEXT STR("', 2)"), STR("b") EMOJI A_BREVE_TILDE);
	CHECK_XPATH_STRING(c, STR("substring('") TEXT STR("', 4)"), A_BREVE_TILDE);
	CHECK_XPATH_STRING(c, STR("substring('") TEXT STR("', 5)"), STR(""));
	CHECK_XPATH_STRING(c, STR("substring('") TEXT STR("', 1, 1)"), A_GRAVE);
	CHECK_XPATH_STRING(c, STR("substring('") TEXT STR("', 0, 3)"), A_GRAVE STR("b"));
	CHECK_XPATH_STRING(c, STR("substring('") TEXT STR("', 3, 1)"), EMOJI);
	CHECK_XPATH_STRING(c, STR("substring('") TEXT STR("', 3, 100)"), EMOJI A_BREVE_TILDE);
	CHECK_XPATH_STRING(c, STR("substring('") TEXT STR("', 6, 1)"), STR(""));

	CHECK_XPATH_STRING(c, STR("translate('") TEXT STR("', '") A_GRAVE A_BREVE_TILDE STR("', 'ae')"), STR("ab") EMOJI STR("e"));
	CHECK_XPATH_STRING(c, STR("translate('") TEXT STR("', 'b', '") EMOJI STR("')"), A_GRAVE EMOJI EMOJI A_BREVE_TILDE);
	CHECK_XPATH_STRING(c, STR("translate('") TEXT STR("', '") EMOJI A_GRAVE STR("', 'x')"), STR("bx") A_BREVE_TILDE);
	CHECK_XPATH_STRING(c, STR("translate('") TEXT STR("', '") A_GRAVE A_GRAVE STR("', 'xy')"), STR("xb") EMOJI A_BREVE_TILDE);

	#undef TEXT
}

#ifndef PUGIXML_WCHAR_MODE
TEST(xpath_function_string_malformed)
{
	xml_node c;

	// malformed characters are kept as is
	CHECK_XPATH_STRING(c, STR("upper-case('a\xe9 b\xf0\x9f c\x80')"), STR("A\xe9 B\xf0\x9f C\x80"));
	CHECK_XPATH_STRING(c, STR("lower-case('\xe0\x80\x80 A')"), STR("\xe0\x80\x80 a"));
	CHECK_XPATH_STRING(c, STR("translate('a\xe9 b', '\xe9', 'x')"), STR("ax b"));
	CHECK_XPATH_NUMBER(c, STR("string-length('a\xe9 b')"), 4);

	// a string can start in the middle of a character
	CHECK_XPATH_STRING(c, STR("translate('\x80 a', '\xc3\x80', 'x')"), STR("\x80 a"));
	CHECK_XPATH_STRING(c, STR("upper-case('\xa0 a')"), STR("\xa0 A"));
}
#endif

TEST_XML(xpath_function_string_join_nested, "<n><m>x<i>1</i>y</m><m>z<i>2</i>w</m><m>q<i>3</i>k</m></n>")
{
	xml_node n = doc.child(STR("n"));

	// the value of an element with several text nodes has to be allocated
	CHECK_XPATH_STRING(n, STR("string-join(m)"), STR("x1yz2wq3k"));
	CHECK_XPATH_STRING(n, STR("string-join(m, ', ')"), STR("x1y, z2w, q3k"));
	CHECK_XPATH_STRING(n, STR("string-join(none, ', ')"), STR(""));
	CHECK_XPATH_STRING(n, STR("concat(string-join(m), '|', string-join(m, concat('-', '-')), '|', m)"), STR("x1yz2wq3k|x1y--z2w--q3k|x1y"));
	CHECK_XPATH_STRING(n, STR("concat(raw(m/i), upper-case(string-join(m)))"), STR("<i>1</i>\nX1YZ2WQ3K"));
}

#endif
