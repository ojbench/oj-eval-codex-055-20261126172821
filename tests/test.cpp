#include "../src.hpp"
#include <cassert>
#include <sstream>

int main() {
    date parsed;
    std::istringstream input("2020 12 30");
    input >> parsed;
    assert(parsed < date(2021, 1, 1));
    assert(!(parsed < parsed));
    mail plain("content", "mark", {2020, 1, 1}, {2020, 1, 10});
    assert(plain.send_status(2030, 1, 1) == "not send");
    air_mail air("a", "b", {2020, 1, 2}, {2020, 1, 8},
                 {2020, 1, 4}, {2020, 1, 6}, "flight");
    const char *air_status[] = {"mail not send", "wait in airport", "wait in airport",
        "in flight", "in flight", "already land", "already land", "already arrive"};
    for (int d = 1; d <= 8; ++d) assert(air.send_status(2020, 1, d) == air_status[d - 1]);
    air_mail air_copy;
    air_copy.copy(&air);
    assert(air_copy.send_status(2020, 1, 4) == "in flight");

    std::string names[] = {"A", "B", "C"};
    date times[] = {{2020, 1, 3}, {2020, 1, 5}, {2020, 1, 7}};
    train_mail train("c", "p", {2020, 1, 2}, {2020, 1, 9}, names, times, 3);
    names[0] = "changed";
    times[0] = {2030, 1, 1};
    const char *train_status[] = {"mail not send", "wait in departure station", "at A",
        "between A and B", "at B", "between B and C", "at C",
        "wait in terminus station", "already arrive"};
    train_mail copied;
    copied.copy(&train);
    copied.copy(&copied);
    train_mail constructed(copied);
    for (int d = 1; d <= 9; ++d) {
        assert(train.send_status(2020, 1, d) == train_status[d - 1]);
        assert(constructed.send_status(2020, 1, d) == train_status[d - 1]);
    }
    train_mail empty;
    train = empty;
    assert(copied.send_status(2020, 1, 3) == "at A");
    copied.copy(&empty);

    car_mail car("goods", "stamp", {2020, 12, 30}, {2021, 1, 3}, 100, "driver");
    assert(car.send_status(2020, 12, 29) == "mail not send");
    assert(car.send_status(2020, 12, 30) == "at 0.000000");
    assert(car.send_status(2021, 1, 1) == "at 33.333333");
    assert(car.send_status(2021, 1, 3) == "already arrive");
    car_mail car_copy;
    car_copy.copy(&car);
    assert(car_copy.send_status(2021, 1, 2) == "at 66.666667");
    std::ostringstream printed;
    auto *old = std::cout.rdbuf(printed.rdbuf());
    car_copy.print();
    std::cout.rdbuf(old);
    assert(printed.str() == "[object] contain: goods\n[mail] postmark: stamp\n[car] driver_name: driver\n");
    object *first = new air_mail(air), *second = new train_mail(constructed);
    obj_swap(first, second);
    assert(first->type() == "train" && second->type() == "air");
    delete first;
    delete second;
}
