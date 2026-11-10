#ifndef FIELD2D_H
#define FIELD2D_H

#include <vector>
#include <stdexcept>

template <typename T>
class Field2D {
public:
    Field2D(size_t columns, size_t rows, const T& init_val = T{}) : columns_ {columns}, rows_ {rows} {
        if (columns == 0 || rows == 0) {
            throw std::invalid_argument("Invalid argument");
        }

        if (columns_ > data_.max_size() / rows_) {
            throw std::invalid_argument("Invalid argument");
        }

        data_.assign(columns_ * rows_, init_val);
    };

    size_t getColumns () const noexcept {
        return columns_;
    }

    size_t getRows () const noexcept {
        return rows_;
    }

    T& operator()(size_t i, size_t j) {
        if (i >= columns_ || j >= rows_) {
            throw std::out_of_range("Out of range");
        }

        return data_[i + j * columns_];
    }

    const T& operator()(size_t i, size_t j) const {
        if (i >= columns_ || j >= rows_) {
            throw std::out_of_range("Out of range");
        }

        return data_[i + j * columns_];
    }


private:
    size_t columns_;
    size_t rows_;

    std::vector<T> data_;
};

#endif // FIELD2D_H
