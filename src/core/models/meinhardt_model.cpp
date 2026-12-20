#include "meinhardt_model.h"

#include <initializer_list>
#include <cmath>
#include <stdexcept>

MeinhardtModel::MeinhardtModel(MeinhardtParams params)
    : params_{params} {
    for (double value : {
                         params.da, params.db, params.dc,
                         params.rho_a, params.rho_b, params.rho_c,
                         params.ka, params.kb}) {

        if (!std::isfinite(value) || value < 0.) {
            throw std::invalid_argument("Invalid argument");
        }
    }

    if (!std::isfinite(params.sigma_a) || !std::isfinite(params.sigma_b)) {
        throw std::invalid_argument("Invalid argument");
    }
}

double MeinhardtModel::f_a(double a, double b, double c) const noexcept {
    return params_.rho_a * (c / (1. + params_.ka * b * b) - a) + params_.sigma_a;
}

double MeinhardtModel::f_b(double a, double b, double c) const noexcept {
    return params_.rho_b * (1. / (1. + params_.kb * a * a * c) - b) + params_.sigma_b;
}

double MeinhardtModel::f_c(double a, double b, double c) const noexcept {
    return params_.rho_c * (b - a * c);
}

const MeinhardtParams& MeinhardtModel::getParams() const noexcept {
    return params_;
}
