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

#endif
