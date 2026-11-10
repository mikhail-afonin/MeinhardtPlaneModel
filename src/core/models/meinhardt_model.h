#ifndef MEINHARDT_MODEL_H
#define MEINHARDT_MODEL_H

struct MeinhardtParams {
    double da;
    double db;
    double dc;

    double rho_a;
    double rho_b;
    double rho_c;

    double ka;
    double kb;

    double sigma_a;
    double sigma_b;
};

class MeinhardtModel {
public:
    explicit MeinhardtModel(MeinhardtParams params);

    double f_a(double a, double b, double c) const noexcept;
    double f_b(double a, double b, double c) const noexcept;
    double f_c(double a, double b, double c) const noexcept;

    const MeinhardtParams& getParams() const noexcept;



private:
    MeinhardtParams params_;
};

#endif // MEINHARDT_MODEL_H
