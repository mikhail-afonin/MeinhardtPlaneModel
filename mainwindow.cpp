#include "mainwindow.h"

#include "csv_export.h"
#include "initial_values.h"
#include "models/meinhardt_model.h"
#include "simulation.h"

#include <QColor>
#include <QDoubleSpinBox>
#include <QFileDialog>
#include <QFont>
#include <QFormLayout>
#include <QGroupBox>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QImage>
#include <QLabel>
#include <QMessageBox>
#include <QPainter>
#include <QPalette>
#include <QRectF>
#include <QSizeF>
#include <QPushButton>
#include <QScrollArea>
#include <QSignalBlocker>
#include <QSizePolicy>
#include <QSlider>
#include <QSpinBox>
#include <QVBoxLayout>
#include <QWidget>

#include <algorithm>
#include <array>
#include <cmath>
#include <exception>
#include <limits>
#include <stdexcept>
#include <utility>

// Виджет только отображает данные: ничего не решает и не меняет в ядре.
class HeatmapWidget : public QWidget {
public:
    explicit HeatmapWidget(QWidget* parent = nullptr) : QWidget(parent) {
        setMinimumSize(200, 200);
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    }

    // Для каждой компоненты шкала фиксируется по всем сохранённым слоям.
    void setField(const Field2D<double>& field,
                  double colorMin, double colorMax,
                  double lx, double ly) {
        const int w = static_cast<int>(field.getColumns());
        const int h = static_cast<int>(field.getRows());

        double localMin = std::numeric_limits<double>::infinity();
        double localMax = -std::numeric_limits<double>::infinity();

        for (int j = 0; j < h; ++j) {
            for (int i = 0; i < w; ++i) {
                const double value = field(i, j);
                if (!std::isfinite(value)) {
                    throw std::runtime_error("Non-finite concentration in heatmap");
                }
                localMin = std::min(localMin, value);
                localMax = std::max(localMax, value);
            }
        }

        // Очень маленькие отличия в почти постоянном поле могут быть
        // лишь ошибками округления. Не растягиваем их на всю палитру.
        const double scale = std::max({1.0, std::abs(colorMin), std::abs(colorMax)});
        const bool almostConstant =
            (colorMax - colorMin) <= 1e-12 * scale;

        QImage image(w, h, QImage::Format_RGB32);
        for (int j = 0; j < h; ++j) {
            for (int i = 0; i < w; ++i) {
                QColor color(140, 155, 165); // ровное поле: нейтральный цвет

                if (!almostConstant) {
                    const double ratio = std::clamp(
                        (field(i, j) - colorMin) / (colorMax - colorMin),
                        0.0, 1.0
                        );
                    color = QColor::fromHsvF((1.0 - ratio) * 0.66, 0.9, 0.95);
                }
                image.setPixelColor(i, h - 1 - j, color);
            }
        }

        image_ = std::move(image);
        lx_ = lx;
        ly_ = ly;

        // Числа не загромождают экран, но доступны при наведении мыши.
        setToolTip(QString("Диапазон текущего слоя: %1 ... %2\n"
                           "Цветовая шкала: %3 ... %4%5")
                       .arg(localMin, 0, 'g', 10)
                       .arg(localMax, 0, 'g', 10)
                       .arg(colorMin, 0, 'g', 10)
                       .arg(colorMax, 0, 'g', 10)
                       .arg(almostConstant ? "\nПочти постоянное поле" : ""));
        update();
    }

protected:
    void paintEvent(QPaintEvent*) override {
        QPainter painter(this);
        painter.fillRect(rect(), palette().brush(QPalette::Base));

        if (image_.isNull()) {
            painter.drawText(rect(), Qt::AlignCenter, "Нет данных");
            return;
        }

        painter.setRenderHint(QPainter::SmoothPixmapTransform);
        QSizeF size(lx_, ly_);
        size.scale(QSizeF(std::max(1, width() - 16),
                          std::max(1, height() - 16)),
                   Qt::KeepAspectRatio);

        const QRectF target((width() - size.width()) / 2.0,
                            (height() - size.height()) / 2.0,
                            size.width(), size.height());
        painter.drawImage(target, image_);
    }

private:
    QImage image_;
    double lx_ = 1.0;
    double ly_ = 1.0;
};

namespace {
QSpinBox* makeIntegerSpin(int value, int minimum, int maximum) {
    auto* spin = new QSpinBox;
    spin->setRange(minimum, maximum);
    spin->setValue(value);
    return spin;
}

QDoubleSpinBox* makeDoubleSpin(double value,
                               double minimum = 0.0,
                               double maximum = 1000.0) {
    auto* spin = new QDoubleSpinBox;
    spin->setDecimals(6);
    spin->setRange(minimum, maximum);
    spin->setSingleStep(0.01);
    spin->setValue(value);
    return spin;
}
} // namespace

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("MeinhardtPlane");

    auto* central = new QWidget(this);
    auto* mainLayout = new QHBoxLayout(central);
    auto* controls = new QWidget;
    auto* controlsLayout = new QVBoxLayout(controls);

    auto* gridGroup = new QGroupBox("Сетка и время");
    auto* gridForm = new QFormLayout(gridGroup);
    nxSpin_ = makeIntegerSpin(40, 2, 300);
    nySpin_ = makeIntegerSpin(40, 2, 300);
    stepsSpin_ = makeIntegerSpin(100, 1, 20000);
    lxSpin_ = makeDoubleSpin(1.0, 0.000001);
    lySpin_ = makeDoubleSpin(1.0, 0.000001);
    timeSpin_ = makeDoubleSpin(1.0, 0.000001);
    gridForm->addRow("Nx:", nxSpin_);
    gridForm->addRow("Ny:", nySpin_);
    gridForm->addRow("M:", stepsSpin_);
    gridForm->addRow("Lx:", lxSpin_);
    gridForm->addRow("Ly:", lySpin_);
    gridForm->addRow("T:", timeSpin_);
    controlsLayout->addWidget(gridGroup);

    auto* modelGroup = new QGroupBox("Параметры Майнхардта");
    auto* modelForm = new QFormLayout(modelGroup);
    const std::array<const char*, 10> names = {
        "Da", "Db", "Dc", "rho_a", "rho_b", "rho_c",
        "Ka", "Kb", "sigma_a", "sigma_b"
    };
    const std::array<double, 10> defaults = {
        0.01, 0.02, 0.05, 0.4, 0.3, 0.2, 1.0, 1.0, 0.05, 0.05
    };
    for (std::size_t i = 0; i < paramsSpin_.size(); ++i) {
        paramsSpin_[i] = makeDoubleSpin(defaults[i], i >= 8 ? -1000.0 : 0.0);
        modelForm->addRow(names[i], paramsSpin_[i]);
    }
    controlsLayout->addWidget(modelGroup);

    auto* initialGroup = new QGroupBox("Начальные условия");
    auto* initialLayout = new QVBoxLayout(initialGroup);

    auto* basesForm = new QFormLayout;
    const std::array<const char*, 3> baseNames = {"A0:", "B0:", "C0:"};
    for (std::size_t p = 0; p < baseSpin_.size(); ++p) {
        baseSpin_[p] = makeDoubleSpin(1.0, -1000.0);
        basesForm->addRow(baseNames[p], baseSpin_[p]);
    }
    initialLayout->addLayout(basesForm);

    // Три пространственные моды, общие номера k_p, l_p,
    // но независимые амплитуды A_p, B_p, C_p.
    for (std::size_t p = 0; p < modeInputs_.size(); ++p) {
        auto* group = new QGroupBox(QString("Мода %1").arg(p + 1));
        auto* layout = new QGridLayout(group);
        auto& mode = modeInputs_[p];

        mode.k = makeIntegerSpin(p == 0 ? 2 : (p == 1 ? 1 : 3), 0, 1000);
        mode.l = makeIntegerSpin(1, 0, 1000);
        mode.a = makeDoubleSpin(p == 0 ? 0.05 : 0.0, -1000.0);
        mode.b = makeDoubleSpin(0.0, -1000.0);
        mode.c = makeDoubleSpin(0.0, -1000.0);

        layout->addWidget(new QLabel("k:"), 0, 0);
        layout->addWidget(mode.k, 0, 1);
        layout->addWidget(new QLabel("l:"), 0, 2);
        layout->addWidget(mode.l, 0, 3);

        layout->addWidget(new QLabel(QString("A%1:").arg(p + 1)), 1, 0);
        layout->addWidget(mode.a, 1, 1);
        layout->addWidget(new QLabel(QString("B%1:").arg(p + 1)), 1, 2);
        layout->addWidget(mode.b, 1, 3);
        layout->addWidget(new QLabel(QString("C%1:").arg(p + 1)), 2, 0);
        layout->addWidget(mode.c, 2, 1);

        initialLayout->addWidget(group);
    }

     auto* initialInfo = new QLabel(
         ""
         );
    initialInfo->setWordWrap(true);
    initialLayout->addWidget(initialInfo);
    controlsLayout->addWidget(initialGroup);

    auto* displayGroup = new QGroupBox("Параметры показа");
    auto* displayForm = new QFormLayout(displayGroup);
    displayStepSpin_ = makeIntegerSpin(10, 1, stepsSpin_->value());
    displayForm->addRow("Каждый N-й шаг:", displayStepSpin_);
    auto* displayInfo = new QLabel(
        "N = 1 — каждый слой, N = 10 — каждый десятый.\n"
        "Начальный и конечный слои сохраняются всегда."
        );
    displayInfo->setWordWrap(true);
    displayForm->addRow(displayInfo);
    controlsLayout->addWidget(displayGroup);
    controlsLayout->addStretch();

    connect(stepsSpin_, &QSpinBox::valueChanged, this, [this](int m) {
        displayStepSpin_->setMaximum(m);
    });

    auto* scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setWidget(controls);
    auto* leftPanel = new QWidget;
    auto* leftLayout = new QVBoxLayout(leftPanel);
    leftLayout->addWidget(scroll);

    runButton_ = new QPushButton("Рассчитать");
    saveButton_ = new QPushButton("Сохранить выбранный слой CSV");
    saveButton_->setEnabled(false);
    leftLayout->addWidget(runButton_);
    leftLayout->addWidget(saveButton_);
    leftPanel->setFixedWidth(410);
    mainLayout->addWidget(leftPanel);

    auto* rightPanel = new QWidget;
    auto* rightLayout = new QVBoxLayout(rightPanel);
    auto* heading = new QLabel("Распределение концентраций");
    QFont headingFont = heading->font();
    headingFont.setPointSize(13);
    headingFont.setBold(true);
    heading->setFont(headingFont);
    rightLayout->addWidget(heading, 0, Qt::AlignCenter);

    timeLabel_ = new QLabel("Текущее время: —    |    Конечное время: —");
    timeLabel_->setAlignment(Qt::AlignCenter);
    rightLayout->addWidget(timeLabel_);

    auto* mapsLayout = new QHBoxLayout;
    const std::array<const char*, 3> titles = {
        "Компонента a", "Компонента b", "Компонента c"
    };
    for (std::size_t i = 0; i < heatmaps_.size(); ++i) {
        auto* group = new QGroupBox(titles[i]);
        auto* layout = new QVBoxLayout(group);
        heatmaps_[i] = new HeatmapWidget(group);
        layout->addWidget(heatmaps_[i]);
        mapsLayout->addWidget(group, 1);
    }
    rightLayout->addLayout(mapsLayout, 1);

    frameSlider_ = new QSlider(Qt::Horizontal);
    frameSlider_->setRange(0, 0);
    frameSlider_->setEnabled(false);
    frameLabel_ = new QLabel("Слои ещё не рассчитаны");
    frameLabel_->setAlignment(Qt::AlignCenter);
    rightLayout->addWidget(frameSlider_);
    rightLayout->addWidget(frameLabel_);

    statusLabel_ = new QLabel("Расчёт ещё не выполнен.");
    statusLabel_->setAlignment(Qt::AlignCenter);
    rightLayout->addWidget(statusLabel_);
    mainLayout->addWidget(rightPanel, 1);

    setCentralWidget(central);
    setMinimumSize(1200, 650);
    resize(1550, 850);

    connect(runButton_, &QPushButton::clicked,
            this, [this]() { runSimulation(); });
    connect(saveButton_, &QPushButton::clicked,
            this, [this]() { saveCsv(); });
    connect(frameSlider_, &QSlider::valueChanged,
            this, [this](int) { showFrame(); });
}

MainWindow::~MainWindow() = default;

void MainWindow::runSimulation() {
    try {
        const auto nx = static_cast<std::size_t>(nxSpin_->value());
        const auto ny = static_cast<std::size_t>(nySpin_->value());
        const auto m = static_cast<std::size_t>(stepsSpin_->value());
        const auto displayStep =
            static_cast<std::size_t>(displayStepSpin_->value());

        const std::size_t frameCount = m / displayStep + 1 +
                                       (m % displayStep != 0 ? 1 : 0);
        const double memoryMiB = static_cast<double>(frameCount) * 3.0 *
                                 static_cast<double>(nx + 1) * static_cast<double>(ny + 1) *
                                 sizeof(double) / (1024.0 * 1024.0);
        if (memoryMiB > 512.0) {
            QMessageBox::warning(this, "Слишком много сохранённых слоёв",
                                 QString("Потребуется примерно %1 МиБ только под поля.\n"
                                         "Увеличьте шаг сохранения слоёв.")
                                     .arg(memoryMiB, 0, 'f', 1));
            return;
        }

        Grid2D grid(nx, ny, m,
                    lxSpin_->value(), lySpin_->value(), timeSpin_->value());
        MeinhardtParams params{
            paramsSpin_[0]->value(), paramsSpin_[1]->value(),
            paramsSpin_[2]->value(), paramsSpin_[3]->value(),
            paramsSpin_[4]->value(), paramsSpin_[5]->value(),
            paramsSpin_[6]->value(), paramsSpin_[7]->value(),
            paramsSpin_[8]->value(), paramsSpin_[9]->value()
        };
        MeinhardtModel model(params);

        InitialValues initial;
        initial.aBase = baseSpin_[0]->value();
        initial.bBase = baseSpin_[1]->value();
        initial.cBase = baseSpin_[2]->value();

        for (const ModeInputs& mode : modeInputs_) {
            initial.modes.push_back({
                static_cast<std::size_t>(mode.k->value()),
                static_cast<std::size_t>(mode.l->value()),
                mode.a->value(), mode.b->value(), mode.c->value()
            });
        }

        auto result = std::make_unique<Simulation>(grid, model, initial, displayStep);
        runButton_->setEnabled(false);
        statusLabel_->setText("Выполняется расчёт...");

        try {
            result->run();
        } catch (...) {
            runButton_->setEnabled(true);
            throw;
        }
        runButton_->setEnabled(true);

        std::array<std::pair<double, double>, 3> newRanges;
        for (auto& range : newRanges) {
            range = {std::numeric_limits<double>::infinity(),
                     -std::numeric_limits<double>::infinity()};
        }

        for (const auto& frame : result->getFrames()) {
            const std::array<const Field2D<double>*, 3> fields = {
                &frame.state.a, &frame.state.b, &frame.state.c
            };
            for (std::size_t k = 0; k < fields.size(); ++k) {
                const auto& field = *fields[k];
                for (std::size_t j = 0; j < field.getRows(); ++j) {
                    for (std::size_t i = 0; i < field.getColumns(); ++i) {
                        const double value = field(i, j);
                        if (!std::isfinite(value)) {
                            throw std::runtime_error("Non-finite concentration");
                        }
                        newRanges[k].first = std::min(newRanges[k].first, value);
                        newRanges[k].second = std::max(newRanges[k].second, value);
                    }
                }
            }
        }

        // Обновление пары simulation_ / ranges_ происходит до работы ползунка.
        simulation_ = std::move(result);
        ranges_ = newRanges;
        const auto count = simulation_->getFrames().size();

        // Не испускаем промежуточных сигналов при перенастройке диапазона.
        {
            const QSignalBlocker blocker(frameSlider_);
            frameSlider_->setRange(0, static_cast<int>(count - 1));
            frameSlider_->setValue(static_cast<int>(count - 1));
        }
        frameSlider_->setEnabled(true);
        saveButton_->setEnabled(true);
        showFrame();
        statusLabel_->setText("Расчёт завершён.");
    } catch (const std::exception& e) {
        runButton_->setEnabled(true);
        if (simulation_) {
            statusLabel_->setText("Ошибка расчёта. Показаны предыдущие результаты.");
        } else {
            statusLabel_->setText("Расчёт завершился ошибкой.");
        }
        QMessageBox::critical(this, "Ошибка расчёта", e.what());
    }
}

void MainWindow::showFrame() {
    if (!simulation_) {
        return;
    }
    const auto& frames = simulation_->getFrames();
    const auto index = static_cast<std::size_t>(frameSlider_->value());
    if (index >= frames.size()) {
        return;
    }

    const auto& frame = frames[index];
    const auto& grid = simulation_->getGrid();
    const auto& state = frame.state;

    heatmaps_[0]->setField(state.a,
                           ranges_[0].first, ranges_[0].second,
                           grid.getLx(), grid.getLy());
    heatmaps_[1]->setField(state.b,
                           ranges_[1].first, ranges_[1].second,
                           grid.getLx(), grid.getLy());
    heatmaps_[2]->setField(state.c,
                           ranges_[2].first, ranges_[2].second,
                           grid.getLx(), grid.getLy());

    const double t = (frame.step == grid.getM()) ? grid.getT() :
                         static_cast<double>(frame.step) * grid.getTau();
    timeLabel_->setText(
        QString("Текущее время: t = %1    |    Конечное время: T = %2")
            .arg(t, 0, 'g', 8).arg(grid.getT(), 0, 'g', 8)
        );
    frameLabel_->setText(
        QString("Временной шаг %1 из %2 (%3 из %4 сохранённых слоёв)")
            .arg(static_cast<qulonglong>(frame.step))
            .arg(static_cast<qulonglong>(grid.getM()))
            .arg(static_cast<qulonglong>(index + 1))
            .arg(static_cast<qulonglong>(frames.size()))
        );
}

void MainWindow::saveCsv() {
    if (!simulation_) {
        return;
    }
    const auto& frame = simulation_->getFrames().at(
        static_cast<std::size_t>(frameSlider_->value()));
    const QString filename = QFileDialog::getSaveFileName(
        this, "Сохранить выбранный слой",
        QString("solution_%1.csv").arg(static_cast<qulonglong>(frame.step)),
        "CSV files (*.csv)");
    if (filename.isEmpty()) {
        return;
    }

    try {
        exportStateCsv(simulation_->getGrid(), frame.state,
                       filename.toStdString());
        statusLabel_->setText(QString("Сохранён слой n = %1")
                                  .arg(static_cast<qulonglong>(frame.step)));
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Ошибка сохранения", e.what());
    }
}
