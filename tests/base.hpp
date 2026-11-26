#ifndef ACM_EXPRESS_TEST_BASE_HPP
#define ACM_EXPRESS_TEST_BASE_HPP
#include <iostream>
class object {
protected:
    std::string contain;
public:
    object() = default;
    object(std::string content) : contain(content) {}
    virtual void copy(object *) = 0;
    virtual std::string send_status(int, int, int) = 0;
    virtual std::string type() = 0;
    virtual void print() { std::cout << "[object] contain: " << contain << '\n'; }
    virtual ~object() = default;
};
#endif
