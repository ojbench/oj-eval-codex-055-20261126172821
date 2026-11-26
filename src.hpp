#ifndef ACM_EXPRESS_SRC_HPP
#define ACM_EXPRESS_SRC_HPP

#include <iostream>
#include <algorithm>
#include "base.hpp"

struct date {
    int year = 0, month = 0, day = 0;
    date() = default;
    date(int y, int m, int d) : year(y), month(m), day(d) {}

    bool operator<(const date &other) const {
        if (year != other.year) return year < other.year;
        if (month != other.month) return month < other.month;
        return day < other.day;
    }

    friend std::istream &operator>>(std::istream &in, date &value) {
        return in >> value.year >> value.month >> value.day;
    }
};

class mail : public object {
protected:
    std::string postmark;
    date send_date, arrive_date;

public:
    mail() = default;
    mail(std::string content, std::string mark, date sent, date arrived)
        : object(content), postmark(mark), send_date(sent), arrive_date(arrived) {}
    ~mail() override = default;

    void copy(object *other) override { *this = *static_cast<mail *>(other); }
    std::string send_status(int, int, int) override { return "not send"; }
    std::string type() override { return "no type"; }
    void print() override {
        object::print();
        std::cout << "[mail] postmark: " << postmark << '\n';
    }
};

class air_mail : public mail {
protected:
    date take_off_date, land_date;
    std::string airlines;

public:
    air_mail() = default;
    air_mail(std::string content, std::string mark, date sent, date arrived,
             date take_off, date land, std::string airline)
        : mail(content, mark, sent, arrived), take_off_date(take_off),
          land_date(land), airlines(airline) {}
    ~air_mail() override = default;

    void copy(object *other) override { *this = *static_cast<air_mail *>(other); }
    std::string send_status(int y, int m, int d) override {
        date query(y, m, d);
        if (query < send_date) return "mail not send";
        if (query < take_off_date) return "wait in airport";
        if (query < land_date) return "in flight";
        if (query < arrive_date) return "already land";
        return "already arrive";
    }
    std::string type() override { return "air"; }
    void print() override {
        mail::print();
        std::cout << "[air] airlines: " << airlines << '\n';
    }
};

class train_mail : public mail {
protected:
    std::string *station_name = nullptr;
    date *station_time = nullptr;
    int len = 0;

    void initialize_stations(const std::string *names, const date *times, int count) {
        std::string *new_names = new std::string[count];
        date *new_times = nullptr;
        try {
            new_times = new date[count];
            for (int i = 0; i < count; ++i) {
                new_names[i] = names[i];
                new_times[i] = times[i];
            }
        } catch (...) {
            delete[] new_names;
            delete[] new_times;
            throw;
        }
        delete[] station_name;
        delete[] station_time;
        station_name = new_names;
        station_time = new_times;
        len = count;
    }

public:
    train_mail() = default;
    train_mail(std::string content, std::string mark, date sent, date arrived,
               std::string *names, date *times, int count)
        : mail(content, mark, sent, arrived) {
        initialize_stations(names, times, count);
    }
    train_mail(const train_mail &other) : mail(other) {
        initialize_stations(other.station_name, other.station_time, other.len);
    }
    train_mail &operator=(const train_mail &other) {
        if (this != &other) {
            initialize_stations(other.station_name, other.station_time, other.len);
            mail::operator=(other);
        }
        return *this;
    }
    ~train_mail() override {
        delete[] station_name;
        delete[] station_time;
    }

    void copy(object *other) override { *this = *static_cast<train_mail *>(other); }
    std::string send_status(int y, int m, int d) override {
        date query(y, m, d);
        if (query < send_date) return "mail not send";
        if (!(query < arrive_date)) return "already arrive";
        if (len == 0) return "wait in departure station";

        // Locate the first station at or after the query date.
        int low = 0, high = len;
        while (low < high) {
            int mid = low + (high - low) / 2;
            if (station_time[mid] < query) low = mid + 1;
            else high = mid;
        }
        if (low == len) return "wait in terminus station";
        if (!(query < station_time[low])) return "at " + station_name[low];
        if (low == 0) return "wait in departure station";
        return "between " + station_name[low - 1] + " and " + station_name[low];
    }
    std::string type() override { return "train"; }
    void print() override {
        mail::print();
        std::cout << "[train] station_num: " << len << '\n';
    }
};

class car_mail : public mail {
protected:
    int total_mile = 0;
    std::string driver;

    static long long days(date value) {
        return static_cast<long long>(value.year) * 360 + value.month * 30LL + value.day;
    }

public:
    car_mail() = default;
    car_mail(std::string content, std::string mark, date sent, date arrived,
             int mile, std::string driver_name)
        : mail(content, mark, sent, arrived), total_mile(mile), driver(driver_name) {}
    ~car_mail() override = default;

    void copy(object *other) override { *this = *static_cast<car_mail *>(other); }
    std::string send_status(int y, int m, int d) override {
        date query(y, m, d);
        if (query < send_date) return "mail not send";
        if (!(query < arrive_date)) return "already arrive";
        double current_mile = static_cast<double>(days(query) - days(send_date)) /
                              static_cast<double>(days(arrive_date) - days(send_date)) *
                              static_cast<double>(total_mile);
        return "at " + std::to_string(current_mile);
    }
    std::string type() override { return "car"; }
    void print() override {
        mail::print();
        std::cout << "[car] driver_name: " << driver << '\n';
    }
};

inline void obj_swap(object *&lhs, object *&rhs) {
    std::swap(lhs, rhs);
}

#endif
