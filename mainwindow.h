


#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include <array>
#include <memory>
#include <utility>

class QSpinBox;
class QDoubleSpinBox;
class QSlider;
class QLabel;
class QPushButton;
class HeatmapWidget;
class Simulation;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

private:
    void runSimulation();
    void showFrame();
    void saveCsv();

    QSpinBox* nxSpin_;
    QSpinBox* nySpin_;
    QSpinBox* stepsSpin_;
    QSpinBox* displayStepSpin_;

    struct ModeInputs {
        QSpinBox* k;
        QSpinBox* l;
        QDoubleSpinBox* a;
        QDoubleSpinBox* b;
        QDoubleSpinBox* c;
    };
    std::array<ModeInputs, 3> modeInputs_;

    QDoubleSpinBox* lxSpin_;
    QDoubleSpinBox* lySpin_;
    QDoubleSpinBox* timeSpin_;

    std::array<QDoubleSpinBox*, 10> paramsSpin_;
    std::array<QDoubleSpinBox*, 3> baseSpin_;

    std::array<HeatmapWidget*, 3> heatmaps_;
    std::array<std::pair<double, double>, 3> ranges_;

    QSlider* frameSlider_;
    QLabel* timeLabel_;
    QLabel* frameLabel_;
    QLabel* statusLabel_;
    QPushButton* runButton_;
    QPushButton* saveButton_;

    std::unique_ptr<Simulation> simulation_;
};

#endif // MAINWINDOW_H

