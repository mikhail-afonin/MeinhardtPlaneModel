#ifndef FIELD2D_H
#define FIELD2D_H

#include <cstddef>
#include <vector>
#include <stdexcept>

template <typename T>
class Field2D {
public:
    Field2D(std::size_t columns, std::size_t rows,
            const T& initial = T{}) : columns_{columns}, rows_{rows} {
        if (columns == 0 || rows == 0 || columns > data_.max_size() / rows) {
            throw std::invalid_argument("Invalid argument");
        }

        data_.assign(columns_ * rows_, initial);
    }

    std::size_t getColumns () const noexcept {
        return columns_;
    }

    std::size_t getRows () const noexcept {
        return rows_;
    }

    T& operator()(std::size_t i, std::size_t j) {
        return data_[index(i, j)];
    }

    const T& operator()(std::size_t i, std::size_t j) const {
        return data_[index(i, j)];
    }


private:
    std::size_t index(std::size_t i, std::size_t j) const {
        if (i >= columns_ || j >= rows_) {
            throw std::out_of_range("Field index out of range");
        }

        return i + j * columns_;
    }

    std::size_t columns_;
    std::size_t rows_;

    std::vector<T> data_;
};

#endif // FIELD2D_H
