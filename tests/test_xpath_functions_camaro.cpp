#ifndef PUGIXML_NO_XPATH

#include "test.hpp"

#include <string>

using namespace pugi;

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

TEST_XML(xpath_function_case_words, "<node/>")
{
	xml_node n = doc.child(STR("node"));

	// digits are kept
	CHECK_XPATH_STRING(n, STR("snake-case('Room 2')"), STR("room_2"));
	CHECK_XPATH_STRING(n, STR("camel-case('Room 2 b')"), STR("room2B"));
	CHECK_XPATH_STRING(n, STR("camel-case('a1 b2')"), STR("a1B2"));
	CHECK_XPATH_STRING(n, STR("camel-case('the 2nd item')"), STR("the2ndItem"));

	// hyphens and underscores separate words
	CHECK_XPATH_STRING(n, STR("snake-case('Hello-World_foo')"), STR("hello_world_foo"));
	CHECK_XPATH_STRING(n, STR("camel-case('Hello-World_foo')"), STR("helloWorldFoo"));
	CHECK_XPATH_STRING(n, STR("snake-case('_id')"), STR("_id"));
	CHECK_XPATH_STRING(n, STR("camel-case('_id')"), STR("id"));

	// other punctuation is dropped
	CHECK_XPATH_STRING(n, STR("snake-case('a.b, c!')"), STR("ab_c"));
	CHECK_XPATH_STRING(n, STR("camel-case('a.b, c!')"), STR("abC"));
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

TEST_XML(xpath_function_string_join_order, "<root><m><_u>1</_u>xy</m><m>a</m></root>")
{
	xml_node root = doc.child(STR("root"));

	CHECK_XPATH_STRING(root, STR("string-join(.//text()/.., '0')"), STR("1xy010a"));
}

TEST_XML(xpath_function_ends_with, "<node a='abc'>report.xml</node>")
{
	xml_node n = doc.child(STR("node"));

	CHECK_XPATH_FAIL(STR("ends-with()"));
	CHECK_XPATH_FAIL(STR("ends-with('a')"));
	CHECK_XPATH_FAIL(STR("ends-with('a', 'b', 'c')"));

	CHECK_XPATH_BOOLEAN(n, STR("ends-with(., '.xml')"), true);
	CHECK_XPATH_BOOLEAN(n, STR("ends-with(@a, 'bc')"), true);
	CHECK_XPATH_BOOLEAN(n, STR("ends-with('abab', 'ab')"), true);
	CHECK_XPATH_BOOLEAN(n, STR("ends-with('abc', 'abc')"), true);
	CHECK_XPATH_BOOLEAN(n, STR("ends-with('abc', 'ab')"), false);
	CHECK_XPATH_BOOLEAN(n, STR("ends-with('bc', 'abc')"), false);
	CHECK_XPATH_BOOLEAN(n, STR("ends-with('abc', '')"), true);
	CHECK_XPATH_BOOLEAN(n, STR("ends-with('', '')"), true);
	CHECK_XPATH_BOOLEAN(n, STR("ends-with('', 'a')"), false);
}

TEST_XML(xpath_function_exists_empty, "<node a=''><b/></node>")
{
	xml_node n = doc.child(STR("node"));

	CHECK_XPATH_FAIL(STR("exists()"));
	CHECK_XPATH_FAIL(STR("exists('a')"));
	CHECK_XPATH_FAIL(STR("exists(a, b)"));
	CHECK_XPATH_FAIL(STR("empty()"));
	CHECK_XPATH_FAIL(STR("empty('')"));
	CHECK_XPATH_FAIL(STR("empty(a, b)"));

	// only the presence of a node matters, not its content
	CHECK_XPATH_BOOLEAN(n, STR("exists(b)"), true);
	CHECK_XPATH_BOOLEAN(n, STR("exists(@a)"), true);
	CHECK_XPATH_BOOLEAN(n, STR("exists(c)"), false);
	CHECK_XPATH_BOOLEAN(n, STR("empty(b)"), false);
	CHECK_XPATH_BOOLEAN(n, STR("empty(@a)"), false);
	CHECK_XPATH_BOOLEAN(n, STR("empty(c)"), true);
}

TEST(xpath_function_abs)
{
	xml_node c;

	CHECK_XPATH_FAIL(STR("abs()"));
	CHECK_XPATH_FAIL(STR("abs(1, 2)"));

	CHECK_XPATH_NUMBER(c, STR("abs(-3.5)"), 3.5);
	CHECK_XPATH_NUMBER(c, STR("abs(3.5)"), 3.5);
	CHECK_XPATH_NUMBER(c, STR("abs('-2')"), 2);
	CHECK_XPATH_NUMBER(c, STR("abs(0)"), 0);
	CHECK_XPATH_NUMBER_NAN(c, STR("abs('x')"));
	CHECK_XPATH_STRING(c, STR("string(abs(-1 div 0))"), STR("Infinity"));
}

TEST(xpath_function_round_precision)
{
	xml_node c;

	CHECK_XPATH_NUMBER(c, STR("round(12.345, 1)"), 12.3);
	CHECK_XPATH_NUMBER(c, STR("round(12.345, 2)"), 12.35);
	CHECK_XPATH_NUMBER(c, STR("round(12.345, 3)"), 12.345);
	CHECK_XPATH_NUMBER(c, STR("round(12.345, 10)"), 12.345);
	CHECK_XPATH_NUMBER(c, STR("round('12.345', '2')"), 12.35);
	CHECK_XPATH_NUMBER(c, STR("round(7.5, 0)"), 8);

	// the decimal digits count, not the binary value
	CHECK_XPATH_STRING(c, STR("string(round(1.005, 2))"), STR("1.01"));
	CHECK_XPATH_STRING(c, STR("string(round(1.255, 2))"), STR("1.26"));
	CHECK_XPATH_BOOLEAN(c, STR("round(0.1 + 0.2, 2) = 0.3"), true);
	CHECK_XPATH_NUMBER(c, STR("round(9007199254740991, 2)"), 9007199254740991.0);

	// carry
	CHECK_XPATH_NUMBER(c, STR("round(9.999, 2)"), 10);
	CHECK_XPATH_NUMBER(c, STR("round(0.05, 1)"), 0.1);
	CHECK_XPATH_NUMBER(c, STR("round(0.04, 1)"), 0);
	CHECK_XPATH_NUMBER(c, STR("round(0.009, 1)"), 0);

	// ties go towards positive infinity
	CHECK_XPATH_NUMBER(c, STR("round(-1.25, 1)"), -1.2);
	CHECK_XPATH_NUMBER(c, STR("round(-1.251, 1)"), -1.3);
	CHECK_XPATH_NUMBER(c, STR("round(-1.26, 1)"), -1.3);

	// negative precision
	CHECK_XPATH_NUMBER(c, STR("round(1250, -2)"), 1300);
	CHECK_XPATH_NUMBER(c, STR("round(1249, -2)"), 1200);
	CHECK_XPATH_NUMBER(c, STR("round(-1250, -2)"), -1200);
	CHECK_XPATH_NUMBER(c, STR("round(60, -2)"), 100);
	CHECK_XPATH_NUMBER(c, STR("round(60, -3)"), 0);

	// special values
	CHECK_XPATH_NUMBER_NAN(c, STR("round('x', 2)"));
	CHECK_XPATH_NUMBER_NAN(c, STR("round(1.5, 'x')"));
	CHECK_XPATH_NUMBER(c, STR("round(0, 2)"), 0);
	CHECK_XPATH_NUMBER(c, STR("round(1.5, 1 div 0)"), 1.5);
	CHECK_XPATH_NUMBER(c, STR("round(1.5, -1 div 0)"), 0);
	CHECK_XPATH_STRING(c, STR("string(round(1 div 0, 2))"), STR("Infinity"));
	CHECK_XPATH_STRING(c, STR("string(round(-1 div 0, 2))"), STR("-Infinity"));
}

TEST_XML(xpath_function_min_max_avg, "<n><v>10</v><v>-3</v><v>9.5</v><neg>-2</neg><neg>-7</neg><bad>1</bad><bad>x</bad><bad>3</bad></n>")
{
	xml_node n = doc.child(STR("n"));

	CHECK_XPATH_FAIL(STR("min()"));
	CHECK_XPATH_FAIL(STR("min(1)"));
	CHECK_XPATH_FAIL(STR("min(a, b)"));
	CHECK_XPATH_FAIL(STR("max()"));
	CHECK_XPATH_FAIL(STR("max(1)"));
	CHECK_XPATH_FAIL(STR("max(a, b)"));
	CHECK_XPATH_FAIL(STR("avg()"));
	CHECK_XPATH_FAIL(STR("avg(1)"));
	CHECK_XPATH_FAIL(STR("avg(a, b)"));

	CHECK_XPATH_NUMBER(n, STR("min(v)"), -3);
	CHECK_XPATH_NUMBER(n, STR("max(v)"), 10);
	CHECK_XPATH_NUMBER(n, STR("avg(v)"), 5.5);
	CHECK_XPATH_NUMBER(n, STR("max(neg)"), -2);
	CHECK_XPATH_NUMBER(n, STR("min(v[. > 0])"), 9.5);
	CHECK_XPATH_NUMBER(n, STR("max(v) - min(v)"), 13);

	// a value that is not a number, or no value at all
	CHECK_XPATH_NUMBER_NAN(n, STR("min(bad)"));
	CHECK_XPATH_NUMBER_NAN(n, STR("max(bad)"));
	CHECK_XPATH_NUMBER_NAN(n, STR("avg(bad)"));
	CHECK_XPATH_NUMBER_NAN(n, STR("min(none)"));
	CHECK_XPATH_NUMBER_NAN(n, STR("max(none)"));
	CHECK_XPATH_NUMBER_NAN(n, STR("avg(none)"));
}

TEST_XML(xpath_function_distinct_values, "<n><t k='x'>b</t><t k='y'>a</t><t k='x'>b</t><g><t k='z'>a<i>c</i></t><t>ac</t><t/><t/></g></n>")
{
	xml_node n = doc.child(STR("n"));

	CHECK_XPATH_FAIL(STR("distinct-values()"));
	CHECK_XPATH_FAIL(STR("distinct-values('a')"));
	CHECK_XPATH_FAIL(STR("distinct-values(1)"));
	CHECK_XPATH_FAIL(STR("distinct-values(a, b)"));

	// the first node of every value is kept, in document order
	CHECK_XPATH_STRING(n, STR("string-join(distinct-values(t), ',')"), STR("b,a"));
	CHECK_XPATH_STRING(n, STR("string-join(distinct-values(.//t), ',')"), STR("b,a,ac,"));
	CHECK_XPATH_STRING(n, STR("string-join(distinct-values(.//t/@k), ',')"), STR("x,y,z"));
	CHECK_XPATH_STRING(n, STR("string-join(distinct-values(g/t[1]/preceding::t), ',')"), STR("b,a"));
	CHECK_XPATH_STRING(n, STR("string-join(distinct-values(g/t | t), ',')"), STR("b,a,ac,"));
	CHECK_XPATH_STRING(n, STR("distinct-values(.//t)"), STR("b"));
	CHECK_XPATH_STRING(n, STR("distinct-values(.//t)[2]"), STR("a"));
	CHECK_XPATH_STRING(n, STR("distinct-values(.//t)[last() - 1]/i"), STR("c"));
	CHECK_XPATH_NUMBER(n, STR("count(distinct-values(.//t))"), 4);
	CHECK_XPATH_NUMBER(n, STR("count(distinct-values(none))"), 0);
	CHECK_XPATH_BOOLEAN(n, STR("exists(distinct-values(none))"), false);
	CHECK_XPATH_BOOLEAN(n, STR("exists(distinct-values(t))"), true);
}

TEST(xpath_function_distinct_values_many)
{
	xml_document doc;
	xml_node n = doc.append_child(STR("n"));

	const char_t* values[] = {STR("c"), STR("a"), STR("ab"), STR("b"), STR("")};

	for (int i = 0; i < 1000; ++i)
		n.append_child(STR("t")).append_child(node_pcdata).set_value(values[i % 5]);

	CHECK_XPATH_STRING(n, STR("string-join(distinct-values(t), ',')"), STR("c,a,ab,b,"));
}

TEST(xpath_function_camaro_node_set_arguments)
{
	CHECK_XPATH_FAIL(STR("string-join('a')"));
	CHECK_XPATH_FAIL(STR("string-join(1, ',')"));
	CHECK_XPATH_FAIL(STR("string-join(a, b, c)"));
	CHECK_XPATH_FAIL(STR("raw('a')"));
	CHECK_XPATH_FAIL(STR("raw(1)"));
}

#endif
