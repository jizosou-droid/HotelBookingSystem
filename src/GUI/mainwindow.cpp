#include "mainwindow.h"

#include <QAbstractItemView>
#include <QApplication>
#include <QButtonGroup>
#include <QCheckBox>
#include <QComboBox>
#include <QDate>
#include <QDateEdit>
#include <QDateTime>
#include <QDialog>
#include <QDialogButtonBox>
#include <QDesktopServices>
#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QFont>
#include <QFormLayout>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QHash>
#include <QHeaderView>
#include <QImageReader>
#include <QInputDialog>
#include <QIntValidator>
#include <QLineEdit>
#include <QLocale>
#include <QMessageBox>
#include <QPainter>
#include <QPainterPath>
#include <QPen>
#include <QPixmap>
#include <QPushButton>
#include <QRegularExpression>
#include <QScrollArea>
#include <QScrollBar>
#include <QSpinBox>
#include <QSplitter>
#include <QStyle>
#include <QTabWidget>
#include <QTextEdit>
#include <QTextStream>
#include <QTime>
#include <QTimeEdit>
#include <QTimer>
#include <QUrl>
#include <QUrlQuery>
#include <QVBoxLayout>
#include <algorithm>
#include <cmath>
#include <functional>

class SnowfallWidget : public QWidget
{
public:
    explicit SnowfallWidget(QWidget *parent = nullptr)
        : QWidget(parent)
    {
        setAttribute(Qt::WA_TransparentForMouseEvents);
        setAttribute(Qt::WA_TranslucentBackground);
        setStyleSheet("background: transparent;");
        for (int i = 0; i < 55; ++i) {
            Snowflake flake;
            flake.x = (i * 37 % 997) / 997.0;
            flake.y = (i * 61 % 991) / 991.0;
            flake.speed = 0.00045 + (i % 8) * 0.00008;
            flake.size = 1 + (i % 3);
            flakes.append(flake);
        }
        timer = new QTimer(this);
        connect(timer, &QTimer::timeout, this, [this] {
            for (Snowflake &flake : flakes) {
                flake.y += flake.speed;
                flake.x += ((flake.size % 3) - 1) * 0.00008;
                if (flake.y > 1.02) {
                    flake.y = -0.03;
                    flake.x = (flake.x + 0.37);
                }
                if (flake.x > 1.02)
                    flake.x -= 1.04;
                if (flake.x < -0.02)
                    flake.x += 1.04;
            }
            update();
        });
        timer->start(25);
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setPen(Qt::NoPen);
        for (const Snowflake &flake : flakes) {
            painter.setBrush(QColor(235, 249, 255, 150));
            painter.drawEllipse(
                QPointF(flake.x * width(), flake.y * height()),
                flake.size, flake.size);
        }
    }

private:
    struct Snowflake {
        double x = 0;
        double y = 0;
        double speed = 0;
        int size = 2;
    };
    QList<Snowflake> flakes;
    QTimer *timer = nullptr;
};

class RevenueChartWidget : public QWidget
{
public:
    explicit RevenueChartWidget(QWidget *parent = nullptr) : QWidget(parent)
    {
        setMinimumHeight(290);
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    }

    void setMonthlyRevenue(const QList<double> &roomValues,
                           const QList<double> &serviceValues,
                           const QStringList &labels,
                           double revenueTotal, double receivableTotal,
                           double paidServiceTotal)
    {
        roomRevenue = roomValues;
        serviceRevenue = serviceValues;
        months = labels;
        totalRevenue = revenueTotal;
        totalReceivable = receivableTotal;
        totalPaidService = paidServiceTotal;
        update();
    }

    void setLightMode(bool light)
    {
        if (lightMode != light) {
            lightMode = light;
            update();
        }
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);

        if (lightMode) {
            // Luxury Ivory & Champagne Gold Light Mode Chart
            painter.setPen(QPen(QColor("#E0D6C5"), 1));
            painter.setBrush(QColor("#FFFFFF"));
            painter.drawRoundedRect(rect().adjusted(0, 0, -1, -1), 14, 14);

            // Subtle gold top accent line
            painter.setPen(Qt::NoPen);
            painter.setBrush(QColor("#C5A25D"));
            painter.drawRoundedRect(QRectF(24, 0, width() - 48, 3), 1.5, 1.5);

            const int padX = 24;
            painter.setPen(QColor("#1A2230"));
            painter.setFont(QFont("Segoe UI", 12, QFont::Bold));
            painter.drawText(QRectF(padX, 16, width() - 280, 24),
                             Qt::AlignLeft | Qt::AlignVCenter,
                             "Biểu đồ doanh thu 6 tháng gần đây");

            const int legendY = 21;
            painter.setFont(QFont("Segoe UI", 9, QFont::DemiBold));
            painter.setPen(Qt::NoPen);
            painter.setBrush(QColor("#B8924A"));
            painter.drawRoundedRect(QRectF(width() - 242, legendY, 12, 12), 3, 3);
            painter.setPen(QColor("#4E5868"));
            painter.drawText(QRectF(width() - 224, legendY - 3, 110, 18),
                             Qt::AlignLeft | Qt::AlignVCenter, "Doanh thu phòng");

            painter.setPen(Qt::NoPen);
            painter.setBrush(QColor("#1E3A5F"));
            painter.drawRoundedRect(QRectF(width() - 106, legendY, 12, 12), 3, 3);
            painter.setPen(QColor("#4E5868"));
            painter.drawText(QRectF(width() - 88, legendY - 3, 68, 18),
                             Qt::AlignLeft | Qt::AlignVCenter, "Dịch vụ");

            const QLocale vietnamese(QLocale::Vietnamese, QLocale::Vietnam);
            painter.setFont(QFont("Segoe UI", 9));
            painter.setPen(QColor("#5B6575"));
            painter.drawText(QRectF(padX, 44, width() - padX * 2, 20),
                             Qt::AlignLeft | Qt::AlignVCenter,
                             QString("Tổng cộng: %1 VND   •   Tiền phòng: %2 VND   •   Dịch vụ hoàn thành: %3 VND")
                                 .arg(vietnamese.toString(qRound64(totalRevenue)),
                                      vietnamese.toString(qRound64(totalReceivable)),
                                      vietnamese.toString(qRound64(totalPaidService))));

            painter.setPen(QPen(QColor("#ECE5D9"), 1));
            painter.drawLine(QPointF(padX, 72), QPointF(width() - padX, 72));

            const QRectF plot(116, 92, width() - 144, height() - 134);
            if (plot.width() <= 0 || plot.height() <= 0)
                return;

            double maximum = 0;
            for (int i = 0; i < roomRevenue.size(); ++i) {
                const double service = i < serviceRevenue.size() ? serviceRevenue[i] : 0;
                maximum = qMax(maximum, roomRevenue[i] + service);
            }
            const bool hasData = maximum > 0;
            if (!hasData)
                maximum = 1000000.0;
            const double axisMaximum = qMax(1000000.0, std::ceil(maximum / 1000000.0) * 1000000.0);

            painter.setFont(QFont("Segoe UI", 8));
            for (int tick = 0; tick <= 4; ++tick) {
                const double fraction = tick / 4.0;
                const double y = plot.bottom() - fraction * plot.height();
                QPen gridPen(tick == 0 ? QColor("#C5A25D") : QColor("#E8E0D4"), 1);
                if (tick > 0)
                    gridPen.setStyle(Qt::DashLine);
                painter.setPen(gridPen);
                painter.drawLine(QPointF(plot.left(), y), QPointF(plot.right(), y));
                painter.setPen(QColor("#5F6978"));
                painter.drawText(QRectF(12, y - 9, 96, 18), Qt::AlignRight | Qt::AlignVCenter,
                                 vietnamese.toString(qRound64(axisMaximum * fraction)));
            }

            if (!hasData) {
                painter.setPen(QColor("#8A6A2F"));
                painter.setFont(QFont("Segoe UI", 10, QFont::Medium));
                painter.drawText(plot, Qt::AlignCenter,
                                 "Chưa có doanh thu phát sinh trong 6 tháng gần đây");
            }

            const int count = qMin(roomRevenue.size(), months.size());
            if (count == 0)
                return;
            const double slot = plot.width() / count;
            const double barWidth = qMin(48.0, slot * 0.52);
            for (int i = 0; i < count; ++i) {
                const double roomValue = roomRevenue[i];
                const double serviceValue = i < serviceRevenue.size() ? serviceRevenue[i] : 0;
                const double roomHeight = roomValue / axisMaximum * plot.height();
                const double serviceHeight = serviceValue / axisMaximum * plot.height();
                const double left = plot.left() + i * slot + (slot - barWidth) / 2;
                painter.setPen(Qt::NoPen);
                if (roomHeight > 0) {
                    QLinearGradient goldGrad(left, plot.bottom() - roomHeight, left, plot.bottom());
                    goldGrad.setColorAt(0, QColor("#CEAD68"));
                    goldGrad.setColorAt(1, QColor("#A6803A"));
                    painter.setBrush(goldGrad);
                    painter.drawRoundedRect(QRectF(left, plot.bottom() - roomHeight,
                                                   barWidth, roomHeight), 6, 6);
                    if (serviceHeight > 0) {
                        painter.drawRect(QRectF(left, plot.bottom() - roomHeight,
                                                barWidth, qMin(6.0, roomHeight)));
                    }
                }
                if (serviceHeight > 0) {
                    QLinearGradient navyGrad(left, plot.bottom() - roomHeight - serviceHeight,
                                             left, plot.bottom() - roomHeight);
                    navyGrad.setColorAt(0, QColor("#2B4B73"));
                    navyGrad.setColorAt(1, QColor("#182E4A"));
                    painter.setBrush(navyGrad);
                    painter.drawRoundedRect(QRectF(left, plot.bottom() - roomHeight - serviceHeight,
                                                   barWidth, serviceHeight), 6, 6);
                }
                const double totalHeight = roomHeight + serviceHeight;
                if (totalHeight > 0) {
                    painter.setPen(QColor("#1A2230"));
                    painter.setFont(QFont("Segoe UI", 8, QFont::Bold));
                    painter.drawText(QRectF(plot.left() + i * slot,
                                            plot.bottom() - totalHeight - 22,
                                            slot, 18),
                                     Qt::AlignHCenter | Qt::AlignVCenter,
                                     vietnamese.toString(qRound64(roomValue + serviceValue)));
                }
                painter.setFont(QFont("Segoe UI", 9, QFont::DemiBold));
                painter.setPen(QColor("#4E5868"));
                painter.drawText(QRectF(plot.left() + i * slot, plot.bottom() + 10,
                                        slot, 20), Qt::AlignHCenter | Qt::AlignTop, months[i]);
            }
            return;
        }

        // Card background with subtle border
        painter.setPen(QPen(QColor("#31536B"), 1));
        painter.setBrush(QColor("#0D2235"));
        painter.drawRoundedRect(rect().adjusted(0, 0, -1, -1), 14, 14);

        const int padX = 24;
        painter.setPen(QColor("#EAFBFF"));
        painter.setFont(QFont("Segoe UI", 12, QFont::Bold));
        painter.drawText(QRectF(padX, 16, width() - 280, 24),
                         Qt::AlignLeft | Qt::AlignVCenter,
                         "Biểu đồ doanh thu 6 tháng gần đây");

        // Legend aligned neatly on the right
        const int legendY = 21;
        painter.setFont(QFont("Segoe UI", 9, QFont::Medium));
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor("#D8B76A"));
        painter.drawRoundedRect(QRectF(width() - 240, legendY, 12, 12), 3, 3);
        painter.setPen(QColor("#F1D58A"));
        painter.drawText(QRectF(width() - 222, legendY - 3, 108, 18),
                         Qt::AlignLeft | Qt::AlignVCenter, "Doanh thu phòng");

        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor("#EAFBFF"));
        painter.drawRoundedRect(QRectF(width() - 106, legendY, 12, 12), 3, 3);
        painter.setPen(QColor("#F1D58A"));
        painter.drawText(QRectF(width() - 88, legendY - 3, 68, 18),
                         Qt::AlignLeft | Qt::AlignVCenter, "Dịch vụ");

        const QLocale vietnamese(QLocale::Vietnamese, QLocale::Vietnam);
        painter.setFont(QFont("Segoe UI", 9));
        painter.setPen(QColor("#AFC6D5"));
        painter.drawText(QRectF(padX, 44, width() - padX * 2, 20),
                         Qt::AlignLeft | Qt::AlignVCenter,
                         QString("Tổng cộng: %1 VND   •   Tiền phòng: %2 VND   •   Dịch vụ hoàn thành: %3 VND")
                             .arg(vietnamese.toString(qRound64(totalRevenue)),
                                  vietnamese.toString(qRound64(totalReceivable)),
                                  vietnamese.toString(qRound64(totalPaidService))));

        // Divider
        painter.setPen(QPen(QColor("#31536B"), 1));
        painter.drawLine(QPointF(padX, 72), QPointF(width() - padX, 72));

        const QRectF plot(116, 92, width() - 144, height() - 134);
        if (plot.width() <= 0 || plot.height() <= 0)
            return;

        double maximum = 0;
        for (int i = 0; i < roomRevenue.size(); ++i) {
            const double service = i < serviceRevenue.size() ? serviceRevenue[i] : 0;
            maximum = qMax(maximum, roomRevenue[i] + service);
        }
        const bool hasData = maximum > 0;
        if (!hasData)
            maximum = 1000000.0;
        const double axisMaximum = qMax(1000000.0, std::ceil(maximum / 1000000.0) * 1000000.0);

        painter.setFont(QFont("Segoe UI", 8));
        for (int tick = 0; tick <= 4; ++tick) {
            const double fraction = tick / 4.0;
            const double y = plot.bottom() - fraction * plot.height();
            QPen gridPen(tick == 0 ? QColor("#D6B36A") : QColor("#31536B"), 1);
            if (tick > 0)
                gridPen.setStyle(Qt::DashLine);
            painter.setPen(gridPen);
            painter.drawLine(QPointF(plot.left(), y), QPointF(plot.right(), y));
            painter.setPen(QColor("#AFC6D5"));
            painter.drawText(QRectF(12, y - 9, 96, 18), Qt::AlignRight | Qt::AlignVCenter,
                             vietnamese.toString(qRound64(axisMaximum * fraction)));
        }

        if (!hasData) {
            painter.setPen(QColor("#F1D58A"));
            painter.setFont(QFont("Segoe UI", 10, QFont::Medium));
            painter.drawText(plot, Qt::AlignCenter,
                             "Chưa có doanh thu phát sinh trong 6 tháng gần đây");
        }

        const int count = qMin(roomRevenue.size(), months.size());
        if (count == 0)
            return;
        const double slot = plot.width() / count;
        const double barWidth = qMin(48.0, slot * 0.52);
        for (int i = 0; i < count; ++i) {
            const double roomValue = roomRevenue[i];
            const double serviceValue = i < serviceRevenue.size() ? serviceRevenue[i] : 0;
            const double roomHeight = roomValue / axisMaximum * plot.height();
            const double serviceHeight = serviceValue / axisMaximum * plot.height();
            const double left = plot.left() + i * slot + (slot - barWidth) / 2;
            painter.setPen(Qt::NoPen);
            if (roomHeight > 0) {
                painter.setBrush(QColor("#9DAFFF"));
                painter.drawRoundedRect(QRectF(left, plot.bottom() - roomHeight,
                                               barWidth, roomHeight), 6, 6);
                if (serviceHeight > 0) {
                    painter.drawRect(QRectF(left, plot.bottom() - roomHeight,
                                            barWidth, qMin(6.0, roomHeight)));
                }
            }
            if (serviceHeight > 0) {
                painter.setBrush(QColor("#FFD36A"));
                painter.drawRoundedRect(QRectF(left, plot.bottom() - roomHeight - serviceHeight,
                                               barWidth, serviceHeight), 6, 6);
            }
            const double totalHeight = roomHeight + serviceHeight;
            if (totalHeight > 0) {
                painter.setPen(QColor("#EAFBFF"));
                painter.setFont(QFont("Segoe UI", 8, QFont::DemiBold));
                painter.drawText(QRectF(plot.left() + i * slot,
                                        plot.bottom() - totalHeight - 22,
                                        slot, 18),
                                 Qt::AlignHCenter | Qt::AlignVCenter,
                                 vietnamese.toString(qRound64(roomValue + serviceValue)));
            }
            painter.setFont(QFont("Segoe UI", 9, QFont::Medium));
            painter.setPen(QColor("#F1D58A"));
            painter.drawText(QRectF(plot.left() + i * slot, plot.bottom() + 10,
                                    slot, 20), Qt::AlignHCenter | Qt::AlignTop, months[i]);
        }
    }

private:
    QList<double> roomRevenue;
    QList<double> serviceRevenue;
    QStringList months;
    double totalRevenue = 0;
    double totalReceivable = 0;
    double totalPaidService = 0;
    bool lightMode = false;
};

static QList<QStringList> readPipeFile(const QString &name);
static QString formatMoney(const QString &value);
static QString dataFilePath(const QString &name);
static void showRoomsGalleryForHotel(QWidget *parent, const QString &hotelId);
static bool chooseVisibleCard(QWidget *parent, const QString &title,
                              const QString &subtitle,
                              const QStringList &options,
                              QString &selected);

static bool chooseVisibleCard(QWidget *parent, const QString &title,
                              const QString &subtitle,
                              const QStringList &options,
                              QString &selected)
{
    if (options.isEmpty())
        return false;
    QDialog dialog(parent);
    dialog.setWindowTitle(title);
    dialog.resize(760, 520);
    dialog.setStyleSheet("QDialog { background: #061522; }");
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    layout->setContentsMargins(22, 18, 22, 18);
    layout->setSpacing(12);
    QLabel *heading = new QLabel(title);
    heading->setStyleSheet("font-size: 20px; font-weight: 800; color: #F4F8FB;");
    QLabel *description = new QLabel(subtitle);
    description->setStyleSheet("color: #F4F8FB;");
    layout->addWidget(heading);
    layout->addWidget(description);
    QScrollArea *scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setStyleSheet("QScrollArea { border: none; background: transparent; }");
    QWidget *body = new QWidget;
    body->setStyleSheet("background: transparent;");
    QVBoxLayout *bodyLayout = new QVBoxLayout(body);
    bodyLayout->setContentsMargins(2, 2, 8, 2);
    bodyLayout->setSpacing(10);

    selected.clear();
    for (const QString &option : options) {
        QPushButton *card = new QPushButton(option);
        card->setCursor(Qt::PointingHandCursor);
        card->setMinimumHeight(58);
        card->setStyleSheet(
            "QPushButton { text-align: left; padding: 12px 16px;"
            " background: #0D2235; color: #F4F8FB; border: 1px solid #31536B;"
            " border-radius: 12px; font-size: 13px; font-weight: 600; }"
            "QPushButton:hover { background: #EAFBFF; color: #155E75;"
            " border: 2px solid #67E8F9; }");
        QObject::connect(card, &QPushButton::clicked, &dialog,
                         [&dialog, &selected, option] {
            selected = option;
            dialog.accept();
        });
        bodyLayout->addWidget(card);
    }
    bodyLayout->addStretch();
    scroll->setWidget(body);
    layout->addWidget(scroll, 1);
    QPushButton *close = new QPushButton("Đóng");
    close->setObjectName("SecondaryBtn");
    QObject::connect(close, &QPushButton::clicked, &dialog, &QDialog::reject);
    layout->addWidget(close, 0, Qt::AlignRight);
    return dialog.exec() == QDialog::Accepted && !selected.isEmpty();
}

static QString initialsFromName(const QString &name)
{
    const QStringList parts = name.trimmed().split(' ', Qt::SkipEmptyParts);
    if (parts.isEmpty())
        return "?";
    if (parts.size() == 1)
        return parts[0].left(2).toUpper();
    return (parts.first().left(1) + parts.last().left(1)).toUpper();
}

static QLabel *makeAvatarCircle(const QString &text, int size,
                                const QString &bgHex, const QString &fgHex,
                                QWidget *parent = nullptr)
{
    QLabel *avatar = new QLabel(initialsFromName(text), parent);
    avatar->setFixedSize(size, size);
    avatar->setAlignment(Qt::AlignCenter);
    avatar->setStyleSheet(QString(
        "background: %1; color: %2; border-radius: %3px;"
        "font-weight: 700; font-size: %4px;")
                              .arg(bgHex, fgHex)
                              .arg(size / 2)
                              .arg(qMax(10, size / 3)));
    return avatar;
}

static QLabel *makePillBadge(const QString &text, const QString &bgHex,
                             const QString &fgHex, QWidget *parent = nullptr)
{
    QLabel *pill = new QLabel(text, parent);
    pill->setAlignment(Qt::AlignCenter);
    pill->setStyleSheet(QString(
        "background: %1; color: %2; border-radius: 10px;"
        "padding: 3px 9px; font-size: 11px; font-weight: 700;")
                            .arg(bgHex, fgHex));
    return pill;
}

struct RestaurantRecommendation {
    QString name;
    QString dishNames;
    QString address;
    double rating;
};

static QList<RestaurantRecommendation> loadRestaurantRecommendations()
{
    QList<RestaurantRecommendation> result;
    QFile file(dataFilePath("restaurant_recommendations.txt"));
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return result;
    QTextStream stream(&file);
    while (!stream.atEnd()) {
        const QStringList fields = stream.readLine().split('|');
        if (fields.size() < 4)
            continue;
        bool ratingOk = false;
        const double rating = fields[3].toDouble(&ratingOk);
        if (!ratingOk)
            continue;
        result.append({fields[0].trimmed(), fields[1].trimmed(),
                       fields[2].trimmed(), rating});
    }
    return result;
}

struct AmenityMenuItem {
    QString name;
    QString unit;
    QString category;
    QString iconText;
    QString iconBg;
    QString iconFg;
    double price;
    QString imagePath;
};

static QList<AmenityMenuItem> defaultAmenityMenu()
{
    return {
        {"Nước lọc",  "chai", "Đồ uống",              "💧", "#E0F2FE", "#0369A1", 10000, "images/nuoc_loc.png"},
        {"Nước ngọt", "lon",  "Đồ uống",              "🥤", "#FCE7F3", "#BE185D", 15000, "images/nuoc_ngot.png"},
        {"Bia",       "lon",  "Đồ uống",              "🍺", "#FEF3C7", "#B45309", 35000, "images/bia.png"},
        {"Snack",     "gói",  "Đồ ăn nhẹ & Tiện ích", "🍿", "#FFEDD5", "#C2410C", 20000, "images/snack.png"},
        {"Khăn ướt",  "cái",  "Đồ ăn nhẹ & Tiện ích", "🧻", "#E0E7FF", "#134E68", 10000, "images/khan_uot.png"}
    };
}

static QList<AmenityMenuItem> loadAmenityMenu()
{
    QList<AmenityMenuItem> result;
    QFile file(dataFilePath("amenity_menu.txt"));
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        for (const AmenityMenuItem &item : defaultAmenityMenu())
            result.append(item);
        return result;
    }
    QTextStream stream(&file);
    while (!stream.atEnd()) {
        const QStringList fields = stream.readLine().split('|');
        if (fields.size() < 8)
            continue;
        bool priceOk = false;
        const double price = fields[6].toDouble(&priceOk);
        if (!priceOk)
            continue;
        result.append({fields[0], fields[1], fields[2], fields[3],
                       fields[4], fields[5], price, fields[7]});
    }
    if (result.isEmpty()) {
        for (const AmenityMenuItem &item : defaultAmenityMenu())
            result.append(item);
    }
    return result;
}

static void saveAmenityMenu(const QList<AmenityMenuItem> &items)
{
    QFile file(dataFilePath("amenity_menu.txt"));
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate))
        return;
    QTextStream stream(&file);
    for (const AmenityMenuItem &item : items) {
        stream << item.name << '|' << item.unit << '|' << item.category << '|'
               << item.iconText << '|' << item.iconBg << '|' << item.iconFg << '|'
               << QString::number(item.price, 'f', 0) << '|' << item.imagePath << '\n';
    }
}

static void ensureAmenityMenuFile()
{
    const QString path = dataFilePath("amenity_menu.txt");
    if (QFile::exists(path))
        return;
    saveAmenityMenu(defaultAmenityMenu());
}

struct QuantityStepper {
    QWidget *container = nullptr;
    QPushButton *minusBtn = nullptr;
    QPushButton *plusBtn = nullptr;
    QLineEdit *input = nullptr;
    int value() const { return input ? input->text().toInt() : 0; }
    void setValue(int v, int minVal = 0, int maxVal = 99)
    {
        if (!input) return;
        const int clamped = qBound(minVal, v, maxVal);
        input->setText(QString::number(clamped));
    }
};

static QuantityStepper createQuantityStepper(int initialValue, int minVal, int maxVal,
                                             std::function<void(int)> onChanged,
                                             QWidget *parent = nullptr)
{
    QuantityStepper s;
    s.container = new QWidget(parent);
    s.container->setStyleSheet("background: transparent;");
    QHBoxLayout *h = new QHBoxLayout(s.container);
    h->setContentsMargins(0, 0, 0, 0);
    h->setSpacing(4);

    s.minusBtn = new QPushButton("-");
    s.minusBtn->setFixedSize(32, 32);
    s.minusBtn->setCursor(Qt::PointingHandCursor);
    s.minusBtn->setStyleSheet(
        "QPushButton { background: #10283B; color: #F4F8FB; border: 1px solid #31536B;"
        " border-radius: 8px; font-size: 16px; font-weight: 700; padding: 0; }"
        "QPushButton:hover { background: #26455F; color: #F4F8FB; }"
        "QPushButton:pressed { background: #5D7891; }");

    s.input = new QLineEdit(QString::number(qBound(minVal, initialValue, maxVal)));
    s.input->setFixedSize(50, 32);
    s.input->setAlignment(Qt::AlignCenter);
    s.input->setValidator(new QIntValidator(minVal, maxVal, s.input));
    s.input->setStyleSheet(
        "QLineEdit { background: #10283B; color: #DDEAF2; border: 1px solid #31536B;"
        " border-radius: 8px; font-size: 13px; font-weight: 700; padding: 0 4px; }"
        "QLineEdit:focus { border: 2px solid #67E8F9; }");

    s.plusBtn = new QPushButton("+");
    s.plusBtn->setFixedSize(32, 32);
    s.plusBtn->setCursor(Qt::PointingHandCursor);
    s.plusBtn->setStyleSheet(
        "QPushButton { background: #67E8F9; color: #F4F8FB; border: none;"
        " border-radius: 8px; font-size: 16px; font-weight: 700; padding: 0; }"
        "QPushButton:hover { background: #134E68; }"
        "QPushButton:pressed { background: #155E75; }");

    h->addWidget(s.minusBtn);
    h->addWidget(s.input);
    h->addWidget(s.plusBtn);

    QObject::connect(s.minusBtn, &QPushButton::clicked, s.input,
                     [input = s.input, minVal, maxVal] {
                         const int next = qBound(minVal, input->text().toInt() - 1, maxVal);
                         input->setText(QString::number(next));
                     });
    QObject::connect(s.plusBtn, &QPushButton::clicked, s.input,
                     [input = s.input, minVal, maxVal] {
                         const int next = qBound(minVal, input->text().toInt() + 1, maxVal);
                         input->setText(QString::number(next));
                     });
    QObject::connect(s.input, &QLineEdit::textChanged, s.container,
                     [onChanged, minVal, maxVal](const QString &text) {
                         bool ok = false;
                         int v = text.toInt(&ok);
                         if (!ok) v = minVal;
                         v = qBound(minVal, v, maxVal);
                         if (onChanged)
                             onChanged(v);
                     });
    return s;
}

static QString resolveImagePath(const QString &storedPath)
{
    if (storedPath.isEmpty())
        return {};
    if (QDir::isAbsolutePath(storedPath))
        return QFile::exists(storedPath) ? storedPath : QString();
    const QString appPath = QApplication::applicationDirPath() + "/" + storedPath;
    if (QFile::exists(appPath))
        return appPath;
    const QString currentPath = QDir::currentPath() + "/" + storedPath;
    if (QFile::exists(currentPath))
        return currentPath;
    const QString parentPath = QFileInfo(QApplication::applicationDirPath())
                                   .dir().filePath(storedPath);
    return QFile::exists(parentPath) ? parentPath : QString();
}

static QString chooseAndStoreImage(QWidget *parent, const QString &title,
                                   const QString &prefix)
{
    const QString source = QFileDialog::getOpenFileName(
        parent, title, {}, "Ảnh (*.png *.jpg *.jpeg *.bmp *.webp)");
    if (source.isEmpty())
        return {};
    QImageReader reader(source);
    if (!reader.canRead()) {
        QMessageBox::warning(parent, "Lỗi ảnh", "Tệp không phải ảnh hợp lệ.");
        return {};
    }

    QDir().mkpath(QApplication::applicationDirPath() + "/images");
    const QString ext = QFileInfo(source).suffix().toLower();
    const QString safePrefix = prefix;
    const QString destination = QApplication::applicationDirPath() + "/images/"
                              + safePrefix + "." + ext;
    QFile::remove(destination);
    if (!QFile::copy(source, destination)) {
        QMessageBox::warning(parent, "Lỗi ảnh", "Không thể lưu ảnh vào thư mục ứng dụng.");
        return {};
    }
    return "images/" + safePrefix + "." + ext;
}

static void showHotelsGallery(QWidget *parent)
{
    const QList<QStringList> hotels = readPipeFile("hotels.txt");
    if (hotels.isEmpty()) {
        QMessageBox::information(parent, "Khách sạn", "Chưa có khách sạn.");
        return;
    }

    QDialog dialog(parent);
    dialog.setWindowTitle("Danh sách khách sạn");
    dialog.resize(900, 660);
    dialog.setStyleSheet("QDialog { background: #061522; }");
    QVBoxLayout *dialogLayout = new QVBoxLayout(&dialog);
    dialogLayout->setContentsMargins(24, 20, 24, 20);
    dialogLayout->setSpacing(14);

    QHBoxLayout *header = new QHBoxLayout;
    QVBoxLayout *titleCol = new QVBoxLayout;
    QLabel *title = new QLabel("Khám phá khách sạn");
    title->setStyleSheet("font-size: 20px; font-weight: 700; color: #F4F8FB;");
    QLabel *subtitle = new QLabel(QString("Hiển thị tất cả %1 khách sạn trong hệ thống").arg(hotels.size()));
    subtitle->setStyleSheet("color: #F4F8FB; font-size: 13px;");
    titleCol->addWidget(title);
    titleCol->addWidget(subtitle);
    header->addLayout(titleCol);
    header->addStretch();
    QLineEdit *filterEdit = new QLineEdit;
    filterEdit->setPlaceholderText("Tìm theo tên hoặc địa chỉ...");
    filterEdit->setFixedWidth(260);
    header->addWidget(filterEdit);
    dialogLayout->addLayout(header);

    QScrollArea *scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setStyleSheet("QScrollArea { border: none; background: transparent; }");
    QWidget *gallery = new QWidget;
    gallery->setStyleSheet("background: transparent;");
    QGridLayout *grid = new QGridLayout(gallery);
    grid->setContentsMargins(4, 4, 4, 4);
    grid->setHorizontalSpacing(16);
    grid->setVerticalSpacing(16);

    QList<QPair<QString, QWidget *>> cards;
    int shown = 0;
    for (const QStringList &hotel : hotels) {
        if (hotel.size() < 3)
            continue;
        QFrame *card = new QFrame;
        card->setMinimumHeight(285);
        card->setStyleSheet(
            "QFrame { background: #0D2235; border: 1px solid #31536B; border-radius: 14px; }"
            "QFrame:hover { border-color: #67E8F9; }");
        QVBoxLayout *cardLayout = new QVBoxLayout(card);
        cardLayout->setContentsMargins(14, 14, 14, 14);
        cardLayout->setSpacing(8);

        QPushButton *image = new QPushButton;
        image->setCursor(Qt::PointingHandCursor);
        image->setFixedHeight(175);
        image->setStyleSheet("background: #26455F; border-radius: 10px; color: #F4F8FB; border: none;");
        bool hasImg = false;
        if (hotel.size() >= 4) {
            const QString imagePath = resolveImagePath(hotel[3]);
            if (!imagePath.isEmpty()) {
                const QPixmap pixmap = QPixmap(imagePath).scaled(
                    370, 175, Qt::KeepAspectRatioByExpanding,
                    Qt::SmoothTransformation);
                image->setIcon(QIcon(pixmap));
                image->setIconSize(pixmap.size());
                hasImg = true;
            }
        }
        if (!hasImg) {
            image->setText("Chọn khách sạn để xem phòng");
            image->setStyleSheet(
                "background: #0D2235; color: #F4F8FB; border: 1px dashed #D6B36A;"
                " border-radius: 10px; font-size: 13px; font-weight: 700;");
        }

        QHBoxLayout *nameRow = new QHBoxLayout;
        QLabel *codePill = makePillBadge(hotel[0], "#EAFBFF", "#134E68");
        codePill->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        QLabel *name = new QLabel(hotel[1]);
        name->setWordWrap(true);
        name->setStyleSheet("font-weight: 700; font-size: 15px; color: #F4F8FB; border: none;");
        nameRow->addWidget(codePill);
        nameRow->addWidget(name, 1);

        QLabel *address = new QLabel("📍 " + hotel[2]);
        address->setWordWrap(true);
        address->setStyleSheet("color: #F4F8FB; font-size: 13px; border: none;");

        QPushButton *viewRoomsBtn = new QPushButton("Xem danh sách phòng");
        viewRoomsBtn->setCursor(Qt::PointingHandCursor);
        viewRoomsBtn->setMinimumHeight(36);
        viewRoomsBtn->setStyleSheet(
            "QPushButton { background: #EAFBFF; color: #134E68; border: none;"
            " border-radius: 8px; font-weight: 600; }"
            "QPushButton:hover { background: #67E8F9; color: #F4F8FB; }");
        const QString hId = hotel[0];
        QObject::connect(image, &QPushButton::clicked, &dialog, [parent, hId] {
            showRoomsGalleryForHotel(parent, hId);
        });
        QObject::connect(viewRoomsBtn, &QPushButton::clicked, &dialog, [parent, hId] {
            showRoomsGalleryForHotel(parent, hId);
        });

        cardLayout->addWidget(image);
        cardLayout->addLayout(nameRow);
        cardLayout->addWidget(address);
        cardLayout->addStretch();
        cardLayout->addWidget(viewRoomsBtn);
        grid->addWidget(card, shown / 2, shown % 2);
        cards.append({hotel[0] + " " + hotel[1] + " " + hotel[2], card});
        ++shown;
    }
    if (shown == 0) {
        QMessageBox::information(parent, "Khách sạn", "Không có dữ liệu khách sạn hợp lệ.");
        return;
    }
    QObject::connect(filterEdit, &QLineEdit::textChanged, &dialog, [cards](const QString &text) {
        const QString needle = text.trimmed();
        for (const auto &pair : cards)
            pair.second->setVisible(needle.isEmpty() ||
                                    pair.first.contains(needle, Qt::CaseInsensitive));
    });
    scroll->setWidget(gallery);
    dialogLayout->addWidget(scroll, 1);
    QPushButton *closeButton = new QPushButton("Đóng");
    closeButton->setMinimumWidth(100);
    dialogLayout->addWidget(closeButton, 0, Qt::AlignRight);
    QObject::connect(closeButton, &QPushButton::clicked, &dialog, &QDialog::accept);
    dialog.exec();
}

static void showRoomsGalleryForHotel(QWidget *parent, const QString &hotelId)
{
    QString hotelName = hotelId;
    for (const QStringList &hotel : readPipeFile("hotels.txt")) {
        if (hotel.size() >= 2 && hotel[0] == hotelId) {
            hotelName = hotel[1];
            break;
        }
    }

    QList<QStringList> rooms;
    for (const QStringList &room : readPipeFile("rooms.txt"))
        if (room.size() >= 5 && room[1] == hotelId)
            rooms.append(room);
    if (rooms.isEmpty()) {
        QMessageBox::information(parent, "Phòng khách sạn",
                                 "Khách sạn này hiện chưa có phòng.");
        return;
    }

    QDialog dialog(parent);
    dialog.setWindowTitle("Phòng - " + hotelName);
    dialog.resize(900, 660);
    dialog.setStyleSheet("QDialog { background: #061522; }");
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    layout->setContentsMargins(24, 20, 24, 20);
    layout->setSpacing(14);
    QLabel *title = new QLabel("Phòng tại " + hotelName);
    title->setStyleSheet("font-size: 20px; font-weight: 700; color: #F4F8FB;");
    QLabel *subtitle = new QLabel(QString("Tổng cộng %1 phòng").arg(rooms.size()));
    subtitle->setStyleSheet("color: #F4F8FB; font-size: 13px;");
    layout->addWidget(title);
    layout->addWidget(subtitle);

    QScrollArea *scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setStyleSheet("QScrollArea { border: none; background: transparent; }");
    QWidget *gallery = new QWidget;
    gallery->setStyleSheet("background: transparent;");
    QGridLayout *grid = new QGridLayout(gallery);
    grid->setContentsMargins(4, 4, 4, 4);
    grid->setHorizontalSpacing(16);
    grid->setVerticalSpacing(16);

    for (int i = 0; i < rooms.size(); ++i) {
        const QStringList &room = rooms[i];
        QFrame *card = new QFrame;
        card->setMinimumHeight(275);
        card->setStyleSheet("QFrame { background: #0D2235; border: 1px solid #31536B; border-radius: 14px; }");
        QVBoxLayout *cardLayout = new QVBoxLayout(card);
        cardLayout->setContentsMargins(14, 14, 14, 14);
        cardLayout->setSpacing(8);
        QLabel *image = new QLabel;
        image->setAlignment(Qt::AlignCenter);
        image->setFixedHeight(165);
        image->setStyleSheet("background: #26455F; border-radius: 10px; color: #F4F8FB; border: none;");
        bool hasImg = false;
        if (room.size() >= 6) {
            const QString imagePath = resolveImagePath(room[5]);
            if (!imagePath.isEmpty()) {
                image->setPixmap(QPixmap(imagePath).scaled(370, 165,
                                                           Qt::KeepAspectRatioByExpanding,
                                                           Qt::SmoothTransformation));
                hasImg = true;
            }
        }
        if (!hasImg) {
            image->setText("Chọn phòng");
            image->setStyleSheet(
                "background: #061522; color: #67E8F9; border: 1px dashed #A5B4FC;"
                " border-radius: 10px; font-size: 13px; font-weight: 700;");
        }

        QHBoxLayout *topRow = new QHBoxLayout;
        QLabel *info = new QLabel(QString("Phòng %1").arg(room[0]));
        info->setStyleSheet("font-weight: 700; font-size: 16px; color: #F4F8FB; border: none;");
        QLabel *status = makePillBadge(room[4] == "1" ? "Còn trống" : "Đã đặt",
                                       room[4] == "1" ? "#DCFCE7" : "#FEE2E2",
                                       room[4] == "1" ? "#15803D" : "#B91C1C");
        topRow->addWidget(info);
        topRow->addStretch();
        topRow->addWidget(status);

        QLabel *typeLabel = new QLabel("Loại phòng: " + room[2]);
        typeLabel->setStyleSheet("color: #F4F8FB; font-size: 13px; border: none;");
        QLabel *price = new QLabel(formatMoney(room[3]) + " VND / đêm");
        price->setStyleSheet("color: #67E8F9; font-size: 15px; font-weight: 700; border: none;");

        cardLayout->addWidget(image);
        cardLayout->addLayout(topRow);
        cardLayout->addWidget(typeLabel);
        cardLayout->addWidget(price);
        grid->addWidget(card, i / 2, i % 2);
    }
    scroll->setWidget(gallery);
    layout->addWidget(scroll, 1);
    QPushButton *closeButton = new QPushButton("Đóng");
    closeButton->setMinimumWidth(100);
    layout->addWidget(closeButton, 0, Qt::AlignRight);
    QObject::connect(closeButton, &QPushButton::clicked, &dialog, &QDialog::accept);
    dialog.exec();
}

static void chooseHotelForRooms(QWidget *parent)
{
    const QList<QStringList> hotels = readPipeFile("hotels.txt");
    if (hotels.isEmpty()) {
        QMessageBox::information(parent, "Khách sạn", "Chưa có khách sạn.");
        return;
    }

    QDialog dialog(parent);
    dialog.setWindowTitle("Chọn khách sạn để xem phòng");
    dialog.resize(840, 600);
    dialog.setStyleSheet("QDialog { background: #061522; }");
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    layout->setContentsMargins(24, 20, 24, 20);
    layout->setSpacing(14);
    QLabel *title = new QLabel("Chọn khách sạn để xem phòng");
    title->setStyleSheet("font-size: 20px; font-weight: 700; color: #F4F8FB;");
    layout->addWidget(title);
    QScrollArea *scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setStyleSheet("QScrollArea { border: none; background: transparent; }");
    QWidget *list = new QWidget;
    list->setStyleSheet("background: transparent;");
    QGridLayout *grid = new QGridLayout(list);
    grid->setContentsMargins(4, 4, 4, 4);
    grid->setHorizontalSpacing(14);
    grid->setVerticalSpacing(14);

    int shown = 0;
    for (const QStringList &hotel : hotels) {
        if (hotel.size() < 3)
            continue;
        QFrame *card = new QFrame;
        card->setStyleSheet(
            "QFrame { background: #0D2235; border: 1px solid #31536B; border-radius: 14px; }"
            "QFrame:hover { border: 2px solid #D6B36A; }");
        QVBoxLayout *cl = new QVBoxLayout(card);
        cl->setContentsMargins(16, 16, 16, 16);
        cl->setSpacing(8);
        QLabel *pill = makePillBadge(hotel[0], "#EAFBFF", "#134E68");
        pill->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        QLabel *name = new QLabel(hotel[1]);
        name->setWordWrap(true);
        name->setStyleSheet("font-size: 16px; font-weight: 700; color: #F4F8FB; border: none;");
        QLabel *addr = new QLabel("📍 " + hotel[2]);
        addr->setWordWrap(true);
        addr->setStyleSheet("color: #F4F8FB; font-size: 13px; border: none;");
        QPushButton *button = new QPushButton("Xem phòng →");
        button->setCursor(Qt::PointingHandCursor);
        button->setMinimumHeight(38);
        const QString hotelId = hotel[0];
        QObject::connect(button, &QPushButton::clicked, &dialog, [&dialog, parent, hotelId] {
            dialog.accept();
            showRoomsGalleryForHotel(parent, hotelId);
        });
        cl->addWidget(pill);
        cl->addWidget(name);
        cl->addWidget(addr);
        cl->addStretch();
        cl->addWidget(button);
        grid->addWidget(card, shown / 2, shown % 2);
        ++shown;
    }
    scroll->setWidget(list);
    layout->addWidget(scroll, 1);
    QPushButton *closeButton = new QPushButton("Đóng");
    closeButton->setMinimumWidth(100);
    layout->addWidget(closeButton, 0, Qt::AlignRight);
    QObject::connect(closeButton, &QPushButton::clicked, &dialog, &QDialog::reject);
    dialog.exec();
}

static bool chooseHotelForBooking(QWidget *parent, QString &selectedHotelId,
                                   const QString &dialogTitleText = "Chọn khách sạn để đặt phòng")
{
    const QList<QStringList> hotels = readPipeFile("hotels.txt");
    if (hotels.isEmpty()) {
        QMessageBox::information(parent, "Đặt phòng", "Chưa có khách sạn.");
        return false;
    }

    QDialog dialog(parent);
    dialog.setWindowTitle("Chọn khách sạn");
    dialog.resize(900, 660);
    dialog.setStyleSheet("QDialog { background: #061522; }");
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    layout->setContentsMargins(24, 20, 24, 20);
    layout->setSpacing(14);
    QLabel *title = new QLabel(dialogTitleText);
    title->setStyleSheet("font-size: 20px; font-weight: 700; color: #F4F8FB;");
    QLabel *sub = new QLabel("Tất cả khách sạn đều hiển thị bên dưới để bạn dễ chọn.");
    sub->setStyleSheet("color: #F4F8FB; font-size: 13px;");
    layout->addWidget(title);
    layout->addWidget(sub);

    QScrollArea *scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setStyleSheet("QScrollArea { border: none; background: transparent; }");
    QWidget *gallery = new QWidget;
    gallery->setStyleSheet("background: transparent;");
    QGridLayout *grid = new QGridLayout(gallery);
    grid->setContentsMargins(4, 4, 4, 4);
    grid->setHorizontalSpacing(16);
    grid->setVerticalSpacing(16);

    const QList<QStringList> allRooms = readPipeFile("rooms.txt");
    int shown = 0;
    for (const QStringList &hotel : hotels) {
        if (hotel.size() < 3)
            continue;
        int freeRooms = 0;
        for (const QStringList &r : allRooms)
            if (r.size() >= 5 && r[1] == hotel[0] && r[4] == "1")
                ++freeRooms;

        QFrame *card = new QFrame;
        card->setMinimumHeight(315);
        card->setStyleSheet(
            "QFrame { background: #0D2235; border: 1px solid #31536B; border-radius: 14px; }"
            "QFrame:hover { border: 2px solid #D6B36A; }");
        QVBoxLayout *cardLayout = new QVBoxLayout(card);
        cardLayout->setContentsMargins(14, 14, 14, 14);
        cardLayout->setSpacing(8);
        QPushButton *image = new QPushButton;
        image->setCursor(Qt::PointingHandCursor);
        image->setFixedHeight(170);
        image->setStyleSheet("background: #26455F; border-radius: 10px; color: #F4F8FB; border: none;");
        bool hasImg = false;
        if (hotel.size() >= 4) {
            const QString imagePath = resolveImagePath(hotel[3]);
            if (!imagePath.isEmpty()) {
                const QPixmap pixmap = QPixmap(imagePath).scaled(
                    370, 170, Qt::KeepAspectRatioByExpanding,
                    Qt::SmoothTransformation);
                image->setIcon(QIcon(pixmap));
                image->setIconSize(pixmap.size());
                hasImg = true;
            }
        }
        if (!hasImg) {
            image->setText("Xem phòng / Chọn phòng");
            image->setStyleSheet(
                "background: #061522; color: #67E8F9; border: 1px dashed #A5B4FC;"
                " border-radius: 10px; font-size: 13px; font-weight: 700;");
        }

        QHBoxLayout *nameRow = new QHBoxLayout;
        QLabel *codePill = makePillBadge(hotel[0], "#EAFBFF", "#134E68");
        QLabel *freePill = makePillBadge(
            freeRooms > 0 ? QString("%1 phòng trống").arg(freeRooms) : "Hết phòng",
            freeRooms > 0 ? "#DCFCE7" : "#FEE2E2",
            freeRooms > 0 ? "#15803D" : "#B91C1C");
        nameRow->addWidget(codePill);
        nameRow->addStretch();
        nameRow->addWidget(freePill);

        QLabel *name = new QLabel(hotel[1]);
        name->setWordWrap(true);
        name->setStyleSheet("font-weight: 700; font-size: 16px; color: #F4F8FB; border: none;");
        QLabel *address = new QLabel("📍 " + hotel[2]);
        address->setWordWrap(true);
        address->setStyleSheet("color: #F4F8FB; font-size: 13px; border: none;");
        QPushButton *selectButton = new QPushButton("Chọn khách sạn này");
        selectButton->setCursor(Qt::PointingHandCursor);
        selectButton->setMinimumHeight(38);

        cardLayout->addWidget(image);
        cardLayout->addLayout(nameRow);
        cardLayout->addWidget(name);
        cardLayout->addWidget(address);
        cardLayout->addStretch();
        cardLayout->addWidget(selectButton);

        const QString hotelId = hotel[0];
        QObject::connect(image, &QPushButton::clicked, &dialog,
                         [&dialog, &selectedHotelId, hotelId] {
            selectedHotelId = hotelId;
            dialog.accept();
        });
        QObject::connect(selectButton, &QPushButton::clicked, &dialog,
                         [&dialog, &selectedHotelId, hotelId] {
            selectedHotelId = hotelId;
            dialog.accept();
        });
        grid->addWidget(card, shown / 2, shown % 2);
        ++shown;
    }
    if (shown == 0)
        return false;
    scroll->setWidget(gallery);
    layout->addWidget(scroll, 1);
    QPushButton *closeButton = new QPushButton("Đóng");
    closeButton->setMinimumWidth(100);
    layout->addWidget(closeButton, 0, Qt::AlignRight);
    QObject::connect(closeButton, &QPushButton::clicked, &dialog, &QDialog::reject);
    return dialog.exec() == QDialog::Accepted && !selectedHotelId.isEmpty();
}

[[maybe_unused]] static bool chooseRoomTypeForBooking(QWidget *parent, const QString &hotelId,
                                     const QList<QStringList> &rooms,
                                     const QList<QStringList> &existingBookings,
                                     QString &selectedType, double &nightlyPrice,
                                     int &maxQuantity)
{
    selectedType.clear();
    nightlyPrice = 0;
    maxQuantity = 0;
    QStringList types;
    for (const QStringList &room : rooms) {
        if (room.size() < 5 || room[1] != hotelId || room[4] != "1")
            continue;
        int availableOfType = 0;
        for (const QStringList &candidate : rooms)
            if (candidate.size() >= 5 && candidate[1] == hotelId &&
                candidate[2] == room[2] && candidate[4] == "1")
                ++availableOfType;
        int waitingOfType = 0;
        for (const QStringList &booking : existingBookings)
            if (booking.size() >= 12 && booking[2] == hotelId &&
                booking[11] == room[2] && booking[3] == "0" &&
                booking[6] == "1" && booking[7] != "1")
                ++waitingOfType;
        if (availableOfType <= waitingOfType || types.contains(room[2]))
            continue;
        types.append(room[2]);
    }
    if (types.isEmpty()) {
        QMessageBox::information(parent, "Đặt phòng",
                                 "Khách sạn hiện không còn loại phòng trống.");
        return false;
    }

    QDialog dialog(parent);
    dialog.setWindowTitle("Chọn loại phòng");
    dialog.resize(820, 620);
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    QLabel *title = new QLabel("Chọn loại phòng");
    QFont titleFont = title->font();
    titleFont.setPointSize(18);
    titleFont.setBold(true);
    title->setFont(titleFont);
    layout->addWidget(title);
    QScrollArea *scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    QWidget *gallery = new QWidget;
    QGridLayout *grid = new QGridLayout(gallery);
    grid->setContentsMargins(12, 12, 12, 12);
    grid->setHorizontalSpacing(16);
    grid->setVerticalSpacing(16);

    int shown = 0;
    for (const QString &type : types) {
        double lowestPrice = 0;
        int availableCount = 0;
        QString imagePath;
        for (const QStringList &room : rooms) {
            if (room.size() >= 5 && room[1] == hotelId &&
                room[2] == type && room[4] == "1") {
                ++availableCount;
                bool priceOk = false;
                const double price = room[3].toDouble(&priceOk);
                if (priceOk && price > 0 &&
                    (lowestPrice == 0 || price < lowestPrice))
                    lowestPrice = price;
                if (room.size() >= 6 && imagePath.isEmpty())
                    imagePath = room[5];
            }
        }
        int waitingCount = 0;
        for (const QStringList &booking : existingBookings)
            if (booking.size() >= 12 && booking[2] == hotelId &&
                booking[11] == type && booking[3] == "0" &&
                booking[6] == "1" && booking[7] != "1")
                ++waitingCount;
        const int available = qMin(20, availableCount - waitingCount);
        if (available < 1)
            continue;

        QPushButton *card = new QPushButton;
        card->setMinimumHeight(260);
        card->setStyleSheet("text-align: left; padding: 10px; background: #0D2235; color: #DDEAF2;");
        QVBoxLayout *cardLayout = new QVBoxLayout(card);
        cardLayout->setContentsMargins(10, 10, 10, 10);
        QLabel *image = new QLabel(card);
        image->setAlignment(Qt::AlignCenter);
        image->setMinimumHeight(180);
        image->setStyleSheet("background: #26455F; border-radius: 8px;");
        if (!imagePath.isEmpty()) {
            const QString resolved = resolveImagePath(imagePath);
            if (!resolved.isEmpty())
                image->setPixmap(QPixmap(resolved).scaled(340, 180,
                                                           Qt::KeepAspectRatio,
                                                           Qt::SmoothTransformation));
        }
        QLabel *name = new QLabel(type);
        name->setStyleSheet("font-weight: bold;");
        QLabel *details = new QLabel(formatMoney(QString::number(lowestPrice, 'f', 0))
                                     + " VND/đêm\nCòn " + QString::number(available) + " phòng");
        cardLayout->addWidget(image);
        cardLayout->addWidget(name);
        cardLayout->addWidget(details);

        QObject::connect(card, &QPushButton::clicked, &dialog,
                         [&dialog, &selectedType, &nightlyPrice, &maxQuantity,
                          type, lowestPrice, available] {
            selectedType = type;
            nightlyPrice = lowestPrice;
            maxQuantity = available;
            dialog.accept();
        });
        grid->addWidget(card, shown / 2, shown % 2);
        ++shown;
    }
    if (shown == 0)
        return false;
    scroll->setWidget(gallery);
    layout->addWidget(scroll);
    QPushButton *closeButton = new QPushButton("Đóng");
    layout->addWidget(closeButton, 0, Qt::AlignRight);
    QObject::connect(closeButton, &QPushButton::clicked, &dialog, &QDialog::reject);
    return dialog.exec() == QDialog::Accepted && !selectedType.isEmpty();
}

static bool chooseRoomsAndDetailsForBooking(QWidget *parent, const QString &hotelId,
                                            QList<QStringList> &selectedRooms,
                                            int &nightsOut,
                                            QString &arrivalDateOut,
                                            QString &arrivalTimeOut)
{
    selectedRooms.clear();
    QString hotelName = hotelId;
    for (const QStringList &h : readPipeFile("hotels.txt"))
        if (h.size() >= 2 && h[0] == hotelId) {
            hotelName = h[1];
            break;
        }
    QList<QStringList> availableRooms;
    for (const QStringList &room : readPipeFile("rooms.txt"))
        if (room.size() >= 5 && room[1] == hotelId && room[4] == "1")
            availableRooms.append(room);
    if (availableRooms.isEmpty()) {
        QMessageBox::information(parent, "Đặt phòng",
                                 "Khách sạn hiện không còn phòng trống.");
        return false;
    }

    QDialog dialog(parent);
    dialog.setWindowTitle("Chọn phòng & Thông tin đặt phòng");
    dialog.resize(980, 720);
    dialog.setStyleSheet("QDialog { background: #061522; }");
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    layout->setContentsMargins(24, 20, 24, 20);
    layout->setSpacing(14);

    // Header bar
    QHBoxLayout *header = new QHBoxLayout;
    QVBoxLayout *titleCol = new QVBoxLayout;
    QLabel *title = new QLabel("Chọn phòng tại " + hotelName);
    title->setStyleSheet("font-size: 20px; font-weight: 700; color: #F4F8FB;");
    QLabel *sub = new QLabel(QString("Hiển thị tất cả %1 phòng còn trống — có thể chọn NHIỀU phòng cùng lúc.")
                                 .arg(availableRooms.size()));
    sub->setStyleSheet("color: #F4F8FB; font-size: 13px;");
    titleCol->addWidget(title);
    titleCol->addWidget(sub);
    header->addLayout(titleCol);
    header->addStretch();

    QPushButton *selectAllBtn = new QPushButton("Chọn tất cả");
    QPushButton *clearAllBtn = new QPushButton("Bỏ chọn");
    const QString outlineStyle =
        "QPushButton { background: #0D2235; color: #F4F8FB; border: 1px solid #31536B;"
        " border-radius: 8px; padding: 7px 14px; font-weight: 600; }"
        "QPushButton:hover { background: #D6B36A; color: #061522; border-color: #D8B76A; }";
    selectAllBtn->setStyleSheet(outlineStyle);
    clearAllBtn->setStyleSheet(outlineStyle);
    selectAllBtn->setCursor(Qt::PointingHandCursor);
    clearAllBtn->setCursor(Qt::PointingHandCursor);
    header->addWidget(selectAllBtn);
    header->addWidget(clearAllBtn);
    layout->addLayout(header);

    // Scrollable grid of ALL available rooms
    QScrollArea *scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setStyleSheet("QScrollArea { border: none; background: transparent; }");
    QWidget *gallery = new QWidget;
    gallery->setStyleSheet("background: transparent;");
    QGridLayout *grid = new QGridLayout(gallery);
    grid->setContentsMargins(4, 4, 4, 4);
    grid->setHorizontalSpacing(14);
    grid->setVerticalSpacing(14);

    QList<QCheckBox *> roomChecks;
    QList<QFrame *> roomCards;
    QLabel *summaryLabel = new QLabel;
    summaryLabel->setStyleSheet("font-size: 14px; font-weight: 700; color: #F4F8FB;");
    QLabel *totalLabel = new QLabel;
    totalLabel->setStyleSheet("font-size: 17px; font-weight: 700; color: #67E8F9;");

    QuantityStepper nightsStepper;
    auto updateSummary = [&]() {
        const int nights = qMax(1, nightsStepper.value());
        int count = 0;
        double perNight = 0;
        for (int i = 0; i < roomChecks.size(); ++i) {
            const bool checked = roomChecks[i]->isChecked();
            roomCards[i]->setStyleSheet(checked
                ? "QFrame { background: #EAFBFF; border: 2px solid #67E8F9; border-radius: 14px; }"
                : "QFrame { background: #0D2235; border: 1px solid #31536B; border-radius: 14px; }");
            if (checked) {
                ++count;
                perNight += availableRooms[i][3].toDouble();
            }
        }
        summaryLabel->setText(QString("Đã chọn: %1 phòng  •  %2 đêm").arg(count).arg(nights));
        totalLabel->setText(formatMoney(QString::number(perNight * nights, 'f', 0)) + " VND");
    };

    nightsStepper = createQuantityStepper(1, 1, 365, [&](int) { updateSummary(); });

    for (int i = 0; i < availableRooms.size(); ++i) {
        const QStringList &room = availableRooms[i];
        QFrame *card = new QFrame;
        card->setMinimumHeight(290);
        card->setStyleSheet("QFrame { background: #0D2235; border: 1px solid #31536B; border-radius: 14px; }");
        QVBoxLayout *cl = new QVBoxLayout(card);
        cl->setContentsMargins(12, 12, 12, 12);
        cl->setSpacing(8);

        QLabel *image = new QLabel;
        image->setAlignment(Qt::AlignCenter);
        image->setFixedHeight(145);
        image->setStyleSheet("background: #26455F; border-radius: 10px; color: #F4F8FB; border: none;");
        bool hasImg = false;
        if (room.size() >= 6) {
            const QString resolved = resolveImagePath(room[5]);
            if (!resolved.isEmpty()) {
                image->setPixmap(QPixmap(resolved).scaled(270, 145,
                                                          Qt::KeepAspectRatioByExpanding,
                                                          Qt::SmoothTransformation));
                hasImg = true;
            }
        }
        if (!hasImg) {
            image->setText("Chọn phòng");
            image->setStyleSheet(
                "background: #061522; color: #67E8F9; border: 1px dashed #A5B4FC;"
                " border-radius: 10px; font-size: 13px; font-weight: 700;");
        }

        QHBoxLayout *topRow = new QHBoxLayout;
        QCheckBox *check = new QCheckBox("Phòng " + room[0]);
        check->setCursor(Qt::PointingHandCursor);
        check->setStyleSheet("QCheckBox { font-size: 15px; font-weight: 700; color: #F4F8FB; background: transparent; spacing: 8px; }");
        QLabel *statusPill = makePillBadge("Trống", "#DCFCE7", "#15803D");
        topRow->addWidget(check);
        topRow->addStretch();
        topRow->addWidget(statusPill);

        QLabel *typeLabel = new QLabel("Loại: " + room[2]);
        typeLabel->setStyleSheet("color: #F4F8FB; font-size: 13px; border: none; background: transparent;");
        QLabel *priceLabel = new QLabel(formatMoney(room[3]) + " VND / đêm");
        priceLabel->setStyleSheet("color: #67E8F9; font-size: 15px; font-weight: 700; border: none; background: transparent;");

        QPushButton *toggleBtn = new QPushButton("Chọn phòng này");
        toggleBtn->setCursor(Qt::PointingHandCursor);
        toggleBtn->setMinimumHeight(34);
        toggleBtn->setStyleSheet(
            "QPushButton { background: #0D2235; color: #F4F8FB; border: 1px solid #31536B; border-radius: 8px; font-weight: 600; }"
            "QPushButton:hover { background: #D6B36A; color: #061522; }");

        QObject::connect(check, &QCheckBox::toggled, &dialog, [toggleBtn, updateSummary](bool checked) {
            toggleBtn->setText(checked ? "✓ Đã chọn" : "Chọn phòng này");
            toggleBtn->setStyleSheet(checked
                ? "QPushButton { background: #67E8F9; color: #F4F8FB; border: none; border-radius: 8px; font-weight: 600; }"
                : "QPushButton { background: #061522; color: #F4F8FB; border: none; border-radius: 8px; font-weight: 600; }"
                  "QPushButton:hover { background: #E0E7FF; color: #134E68; }");
            updateSummary();
        });
        QObject::connect(toggleBtn, &QPushButton::clicked, check, &QCheckBox::toggle);

        cl->addWidget(image);
        cl->addLayout(topRow);
        cl->addWidget(typeLabel);
        cl->addWidget(priceLabel);
        cl->addStretch();
        cl->addWidget(toggleBtn);
        grid->addWidget(card, i / 3, i % 3);
        roomChecks.append(check);
        roomCards.append(card);
    }
    scroll->setWidget(gallery);
    layout->addWidget(scroll, 1);

    // Stay details panel directly visible
    QFrame *detailsCard = new QFrame;
    detailsCard->setStyleSheet("QFrame { background: #0D2235; border: 1px solid #31536B; border-radius: 14px; }");
    QHBoxLayout *dl = new QHBoxLayout(detailsCard);
    dl->setContentsMargins(18, 14, 18, 14);
    dl->setSpacing(20);

    QLabel *nightsLbl = new QLabel("Số đêm:");
    nightsLbl->setStyleSheet("font-weight: 600; color: #F4F8FB; border: none;");
    QLabel *dateLbl = new QLabel("Ngày nhận phòng:");
    dateLbl->setStyleSheet("font-weight: 600; color: #F4F8FB; border: none;");
    QDateEdit *dateEdit = new QDateEdit(QDate::currentDate().addDays(1));
    dateEdit->setDisplayFormat("dd/MM/yyyy");
    dateEdit->setMinimumDate(QDate::currentDate().addDays(1));
    dateEdit->setCalendarPopup(true);
    dateEdit->setMinimumHeight(34);
    dateEdit->setStyleSheet("QDateEdit { background: #10283B; color: #DDEAF2; border: 1px solid #31536B; border-radius: 8px; padding: 4px 10px; font-weight: 600; }");

    QLabel *timeLbl = new QLabel("Giờ nhận dự kiến:");
    timeLbl->setStyleSheet("font-weight: 600; color: #F4F8FB; border: none;");
    QTimeEdit *timeEdit = new QTimeEdit(QTime(14, 0));
    timeEdit->setDisplayFormat("HH:mm");
    timeEdit->setMinimumHeight(34);
    timeEdit->setStyleSheet("QTimeEdit { background: #10283B; color: #DDEAF2; border: 1px solid #31536B; border-radius: 8px; padding: 4px 10px; font-weight: 600; }");

    dl->addWidget(nightsLbl);
    dl->addWidget(nightsStepper.container);
    dl->addSpacing(8);
    dl->addWidget(dateLbl);
    dl->addWidget(dateEdit);
    dl->addSpacing(8);
    dl->addWidget(timeLbl);
    dl->addWidget(timeEdit);
    dl->addStretch();
    layout->addWidget(detailsCard);

    // Sticky footer bar
    QFrame *footer = new QFrame;
    footer->setStyleSheet("QFrame { background: #0D2235; border: 1px solid #31536B; border-radius: 14px; }");
    QHBoxLayout *fl = new QHBoxLayout(footer);
    fl->setContentsMargins(18, 12, 18, 12);
    QVBoxLayout *sumCol = new QVBoxLayout;
    sumCol->setSpacing(2);
    sumCol->addWidget(summaryLabel);
    sumCol->addWidget(totalLabel);
    fl->addLayout(sumCol);
    fl->addStretch();
    QPushButton *cancelBtn = new QPushButton("Hủy");
    cancelBtn->setStyleSheet(outlineStyle);
    cancelBtn->setMinimumHeight(40);
    QPushButton *confirmBtn = new QPushButton("Xác nhận đặt phòng");
    confirmBtn->setCursor(Qt::PointingHandCursor);
    confirmBtn->setMinimumHeight(40);
    confirmBtn->setMinimumWidth(180);
    fl->addWidget(cancelBtn);
    fl->addWidget(confirmBtn);
    layout->addWidget(footer);

    QObject::connect(selectAllBtn, &QPushButton::clicked, &dialog, [roomChecks] {
        for (QCheckBox *c : roomChecks) c->setChecked(true);
    });
    QObject::connect(clearAllBtn, &QPushButton::clicked, &dialog, [roomChecks] {
        for (QCheckBox *c : roomChecks) c->setChecked(false);
    });
    QObject::connect(cancelBtn, &QPushButton::clicked, &dialog, &QDialog::reject);
    QObject::connect(confirmBtn, &QPushButton::clicked, &dialog, [&] {
        selectedRooms.clear();
        for (int i = 0; i < roomChecks.size(); ++i)
            if (roomChecks[i]->isChecked())
                selectedRooms.append(availableRooms[i]);
        if (selectedRooms.isEmpty()) {
            QMessageBox::information(&dialog, "Đặt phòng", "Hãy chọn ít nhất 1 phòng.");
            return;
        }
        nightsOut = qMax(1, nightsStepper.value());
        arrivalDateOut = dateEdit->date().toString("dd/MM/yyyy");
        arrivalTimeOut = timeEdit->time().toString("HH:mm");
        dialog.accept();
    });

    updateSummary();
    return dialog.exec() == QDialog::Accepted && !selectedRooms.isEmpty();
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      sidebar(nullptr),
      sidebarUserName(nullptr),
      sidebarUserRole(nullptr),
      loginUsernameEdit(nullptr),
      loginPasswordEdit(nullptr),
      customerPortalButton(nullptr),
      logoutButton(nullptr),
      refreshButton(nullptr),
      employeeRegisterButton(nullptr),
      employeeInboxButton(nullptr),
      employeeNavButton(nullptr),
      customerCareButton(nullptr),
      employeeUnreadBanner(nullptr),
      employeeUnreadBannerLabel(nullptr),
      customerUnreadBanner(nullptr),
      customerUnreadBannerLabel(nullptr),
      employeeTabs(nullptr),
      empPendingCheckInValue(nullptr),
      empCheckedInValue(nullptr),
      empPendingServiceValue(nullptr),
      empUnreadMsgValue(nullptr),
      custStayCountValue(nullptr),
      custServiceCountValue(nullptr),
      custUnreadMsgValue(nullptr),
      hotelTable(nullptr),
      roomTable(nullptr),
      customerTable(nullptr),
      bookingTable(nullptr),
      reviewTable(nullptr),
      serviceTable(nullptr),
      customerSessionLabel(nullptr),
      employeeSessionLabel(nullptr),
      employeeBookingTable(nullptr),
      employeeServiceTable(nullptr),
      revenueChart(nullptr),
      unreadPollTimer(nullptr),
      snowfallWidget(nullptr),
      hotelCardValue(nullptr),
      roomCardValue(nullptr),
      customerCardValue(nullptr),
      bookingCardValue(nullptr),
      checkedInCardValue(nullptr),
      checkedOutCardValue(nullptr),
      serviceCardValue(nullptr),
      serviceConfirmedCardValue(nullptr),
      totalRevenueCardValue(nullptr),
      checkoutReceivableCardValue(nullptr),
      paidServiceCardValue(nullptr),
      themeToggleButton(nullptr)
{
    resize(1320, 820);
    setMinimumSize(1020, 660);
    setWindowTitle("HotelHub Management System");

    QWidget *central = new QWidget(this);
    QHBoxLayout *mainLayout = new QHBoxLayout(central);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    stack = new QStackedWidget;
    sidebar = createSidebar();
    mainLayout->addWidget(sidebar);
    stack->addWidget(createLoginPage());                                        // 0
    stack->addWidget(createDashboard());                                        // 1
    stack->addWidget(createTablePage("Khách sạn",
                                     {"Mã KS", "Tên khách sạn", "Địa chỉ", "Ảnh"},
                                     &hotelTable, true));                       // 2
    stack->addWidget(createTablePage("Phòng",
                                     {"Số phòng", "Mã KS", "Loại phòng", "Giá / đêm", "Trạng thái", "Ảnh"},
                                     &roomTable, true));                        // 3
    stack->addWidget(createTablePage("Khách hàng",
                                     {"Tài khoản", "Họ tên", "Số điện thoại"},
                                     &customerTable, true));                    // 4
    stack->addWidget(createTablePage("Đặt phòng",
                                     {"ID", "Tài khoản", "Mã KS", "Số phòng", "Số đêm",
                                      "Tổng tiền", "Ngày nhận", "Giờ nhận dự kiến",
                                      "Trạng thái",
                                      "Thời gian check-in", "Thời gian check-out"},
                                     &bookingTable, true));                     // 5
    stack->addWidget(createTablePage("Đánh giá",
                                     {"Tài khoản", "Mã KS", "Số phòng", "Số sao", "Nhận xét"},
                                     &reviewTable, false));                     // 6
    stack->addWidget(createCustomerPortalPage());                               // 7
    stack->addWidget(createEmployeePortalPage());                               // 8
    stack->addWidget(createTablePage("Dịch vụ",
                                     {"Mã DV", "Tên dịch vụ", "Loại", "Đơn giá", "Trạng thái"},
                                     &serviceTable, true));                     // 9

    mainLayout->addWidget(stack, 1);
    setCentralWidget(central);
    snowfallWidget = new SnowfallWidget(this);
    snowfallWidget->setGeometry(rect());
    snowfallWidget->raise();
    themeToggleButton = new QPushButton(QChar(0x263E), this);
    themeToggleButton->setObjectName("ThemeToggleButton");
    themeToggleButton->setFixedSize(42, 42);
    themeToggleButton->setToolTip("Chuyen sang che do sang");
    themeToggleButton->setStyleSheet(
        "QPushButton#ThemeToggleButton { background: #061522; color: #FFFFFF; "
        "border: 1px solid #31536B; border-radius: 21px; font-size: 20px; }"
        "QPushButton#ThemeToggleButton:hover { background: #0D2235; }");
    connect(themeToggleButton, &QPushButton::clicked, this, &MainWindow::toggleTheme);
    themeToggleButton->move(width() - 58, 14);
    themeToggleButton->raise();

    setStyleSheet(R"(
        QMainWindow, QWidget {
            background: #061522;
            color: #DDEAF2;
            font-family: "Segoe UI", sans-serif;
            font-size: 13px;
        }
        #Sidebar {
            background: #071827;
            border-right: 1px solid #1B4259;
        }
        #Sidebar QLabel {
            color: #F8FAFC;
            background: transparent;
        }
        #Sidebar QPushButton {
            color: #F4F8FB;
            background: transparent;
            border: none;
            text-align: left;
            padding: 10px 12px;
            border-radius: 8px;
            font-size: 13px;
            font-weight: 500;
        }
        #Sidebar QPushButton:hover {
            background: #123B56;
            color: #67E8F9;
        }
        #Sidebar QPushButton:pressed {
            background: #15556F;
        }
        #Sidebar QPushButton[hasUnread="true"] {
            background: #991B1B;
            color: #FFFFFF;
            font-weight: 700;
        }
        #Sidebar QPushButton[hasUnread="true"]:hover {
            background: #B91C1C;
        }
        QLineEdit, QTextEdit, QDateEdit, QTimeEdit {
            background: #0D2033;
            color: #F4F8FB;
            border: 1px solid #31536B;
            border-radius: 8px;
            padding: 9px 12px;
        }
        QLineEdit:focus, QTextEdit:focus, QDateEdit:focus, QTimeEdit:focus {
            border: 1px solid #67E8F9;
        }
        QTableWidget {
            background: #0D2135;
            border: 1px solid #23455D;
            gridline-color: #1E3B52;
            alternate-background-color: #10283E;
            selection-background-color: #15556F;
            selection-color: #FFFFFF;
        }
        QHeaderView::section {
            background: #10283E;
            color: #F4F8FB;
            border: none;
            border-bottom: 1px solid #D6B36A;
            padding: 11px 10px;
            font-weight: 700;
            font-size: 12px;
        }
        QTableWidget::item {
            padding: 8px 10px;
            border-bottom: 1px solid #1E3B52;
            color: #DDEAF2;
        }
        QTableWidget::item:selected {
            background: #15556F;
            color: #FFFFFF;
        }
        QPushButton {
            background: #67E8F9;
            color: #061522;
            border: none;
            border-radius: 8px;
            padding: 8px 16px;
            font-weight: 700;
            font-size: 13px;
        }
        QPushButton:hover { background: #A5F3FC; }
        QPushButton:pressed { background: #22D3EE; }
        QPushButton:disabled { background: #355166; color: #8FA7B8; }
        QPushButton#SecondaryBtn {
            background: #0D2235;
            color: #F4F8FB;
            border: 1px solid #31536B;
        }
        QPushButton#SecondaryBtn:hover { background: #173E63; border-color: #67E8F9; }
        QPushButton#DangerBtn {
            background: #4A1717;
            color: #FFD6D6;
            border: 1px solid #B04A4A;
        }
        QPushButton#DangerBtn:hover { background: #DC2626; color: #FFFFFF; border-color: #DC2626; }
        QPushButton#SuccessBtn {
            background: #1F3A25;
            color: #B7F7C9;
            border: 1px solid #4D8A5C;
        }
        QPushButton#SuccessBtn:hover { background: #16A34A; color: #FFFFFF; border-color: #16A34A; }
        QTabWidget::pane {
            border: 1px solid #31536B;
            border-radius: 12px;
            background: #0D2235;
            top: -1px;
        }
        QTabBar::tab {
            background: transparent;
            color: #F4F8FB;
            padding: 10px 20px;
            margin-right: 4px;
            border-bottom: 3px solid transparent;
            font-weight: 600;
            font-size: 13px;
        }
        QTabBar::tab:selected {
            color: #67E8F9;
            border-bottom: 3px solid #67E8F9;
        }
        QTabBar::tab:hover {
            color: #F4F8FB;
        }
        QDialog { background: #061522; }
        QScrollArea { border: none; background: transparent; }
        QScrollBar:vertical {
            background: transparent; width: 8px; margin: 2px;
        }
        QScrollBar::handle:vertical {
            background: #5D7891; min-height: 28px; border-radius: 4px;
        }
        QScrollBar::handle:vertical:hover { background: #67E8F9; }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }
        QScrollBar:horizontal {
            background: transparent; height: 8px; margin: 2px;
        }
        QScrollBar::handle:horizontal {
            background: #5D7891; min-width: 28px; border-radius: 4px;
        }
        QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal { width: 0; }
    )");

    unreadPollTimer = new QTimer(this);
    connect(unreadPollTimer, &QTimer::timeout, this, [this] {
        if (!currentEmployee.isEmpty() || !currentCustomer.isEmpty()) {
            updateSupportUnreadBadge();
            refreshPortalSummaries();
        }
    });
    unreadPollTimer->start(2000);

    ensureAmenityMenuFile();
    qApp->installEventFilter(this);
    refreshAll();
    updateAccessControl();
}

static double srgbLuminance(const QColor &c)
{
    if (!c.isValid())
        return 1.0;
    return (0.299 * c.red() + 0.587 * c.green() + 0.114 * c.blue()) / 255.0;
}

static QString mapColorToLuxuryLight(const QString &rawHex, bool isBg, bool isBorder)
{
    const QString h = rawHex.toUpper();
    if (isBg) {
        static const QHash<QString, QString> bgMap = {
            {"#061522", "#F6F2EB"}, {"#071827", "#F2EDE3"}, {"#091827", "#F6F2EB"},
            {"#0D2033", "#FAF8F4"}, {"#0D2135", "#FFFFFF"}, {"#0D2235", "#FFFFFF"},
            {"#101F33", "#FFFFFF"}, {"#10283B", "#FAF7F1"}, {"#10283E", "#F8F3E9"},
            {"#12304A", "#F3EBDC"}, {"#12324A", "#F3EBDC"}, {"#123B56", "#EDE2CC"},
            {"#134E68", "#9F7B38"}, {"#15556F", "#EFE4CE"}, {"#155E75", "#B8924A"},
            {"#173E63", "#F4ECDC"}, {"#17352F", "#ECFDF5"}, {"#1F3A25", "#ECFDF5"},
            {"#3A3220", "#FBF4E4"}, {"#4A1717", "#FEF2F2"}, {"#450A0A", "#991B1B"},
            {"#355166", "#EAE4DA"}, {"#17120A", "#1C2433"}, {"#5A451F", "#7D602B"},
            {"#1E293B", "#222C3D"}, {"#26455F", "#E8DFCF"}, {"#67E8F9", "#B8924A"},
            {"#63CFFF", "#A6803A"}, {"#22D3EE", "#9F7B38"}, {"#A5F3FC", "#C9A762"},
            {"#D6B36A", "#B8924A"}, {"#D8B76A", "#C4A056"}, {"#A97832", "#8A6A2F"},
            {"#5668D9", "#1E3A5F"}, {"#4454C4", "#162C49"}, {"#D97706", "#B45309"},
            {"#EAFBFF", "#FBF4E4"}
        };
        if (bgMap.contains(h))
            return bgMap.value(h);
        return h;
    }
    if (isBorder) {
        static const QHash<QString, QString> bdMap = {
            {"#061522", "#DDD3C2"}, {"#1B4259", "#E6DEC8"}, {"#1E3B52", "#E8E0D4"},
            {"#23455D", "#E2D9C9"}, {"#26455F", "#DFD5C5"}, {"#2A6F97", "#DDD2BE"},
            {"#31536B", "#DDD3C2"}, {"#5D7891", "#C5B9A5"}, {"#67E8F9", "#C5A25D"},
            {"#63CFFF", "#B8924A"}, {"#22D3EE", "#1E3A5F"}, {"#6EE7B7", "#16A34A"},
            {"#A8843D", "#C5A25D"}, {"#D6B36A", "#C5A25D"}, {"#B04A4A", "#E6A2A2"},
            {"#4D8A5C", "#9BD5B0"}, {"#1E293B", "#313C4E"}
        };
        if (bdMap.contains(h))
            return bdMap.value(h);
        return h;
    }
    // Foreground / text color
    static const QHash<QString, QString> fgMap = {
        {"#F4F8FB", "#1A2230"}, {"#DDEAF2", "#1F2937"}, {"#EAFBFF", "#1A2230"},
        {"#F8FAFC", "#1A2230"}, {"#AFC6D5", "#566071"}, {"#91A9BA", "#647082"},
        {"#8FA7B8", "#6B7280"}, {"#F1D58A", "#8A6A2F"}, {"#D6B36A", "#8A6A2F"},
        {"#D8B76A", "#8A6A2F"}, {"#FFD36A", "#8A6A2F"}, {"#67E8F9", "#8A6A2F"},
        {"#63CFFF", "#8A6A2F"}, {"#22D3EE", "#1E3A5F"}, {"#A5F3FC", "#8A6A2F"},
        {"#B7F7C9", "#166534"}, {"#6EE7B7", "#166534"}, {"#FFD6D6", "#991B1B"},
        {"#FCA5A5", "#991B1B"}, {"#DDE3FF", "#3730A3"}, {"#A5B4FC", "#3730A3"},
        {"#061522", "#1A2230"}, {"#FFFFFF", "#1A2230"}
    };
    if (fgMap.contains(h))
        return fgMap.value(h);
    return h;
}

static QString transformCssBlockToLight(const QString &blockBody, bool isButtonOrHeader)
{
    static const QRegularExpression hexRe("#[0-9A-Fa-f]{6}");
    QStringList decls = blockBody.split(';');
    QStringList out;

    // First pass: transform backgrounds & borders and detect effective block background color
    QColor detectedBg;
    bool hasBg = false;
    bool hasTransparentBg = false;
    QStringList processed;
    for (const QString &rawDecl : decls) {
        QString d = rawDecl.trimmed();
        if (d.isEmpty())
            continue;
        const int colon = d.indexOf(':');
        if (colon < 0) {
            processed.append(d);
            continue;
        }
        const QString prop = d.left(colon).trimmed().toLower();
        QString val = d.mid(colon + 1).trimmed();

        if (prop == "background" || prop == "background-color") {
            if (val.compare("transparent", Qt::CaseInsensitive) == 0 ||
                val.compare("none", Qt::CaseInsensitive) == 0) {
                hasTransparentBg = true;
            } else if (val.contains("qlineargradient", Qt::CaseInsensitive)) {
                QRegularExpressionMatchIterator it = hexRe.globalMatch(val);
                QString updated = val;
                QStringList seen;
                while (it.hasNext()) {
                    const QString hex = it.next().captured(0);
                    if (!seen.contains(hex, Qt::CaseInsensitive)) {
                        seen.append(hex);
                        updated.replace(hex, mapColorToLuxuryLight(hex, true, false),
                                        Qt::CaseInsensitive);
                    }
                }
                val = updated;
                QRegularExpressionMatch m = hexRe.match(val);
                if (m.hasMatch()) {
                    detectedBg = QColor(m.captured(0));
                    hasBg = true;
                }
            } else if (val.contains("rgba(", Qt::CaseInsensitive)) {
                // Soften tinted translucent overlays for ivory/white surfaces
                val.replace("rgba(15,118,110,0.35)", "rgba(197,162,93,0.16)", Qt::CaseInsensitive);
                val.replace("rgba(103,232,249,0.07)", "rgba(197,162,93,0.10)", Qt::CaseInsensitive);
                val.replace("rgba(255,255,255,0.12)", "rgba(255,255,255,0.18)", Qt::CaseInsensitive);
                hasTransparentBg = true;
            } else {
                QRegularExpressionMatchIterator it = hexRe.globalMatch(val);
                QString updated = val;
                while (it.hasNext()) {
                    const QString hex = it.next().captured(0);
                    const QString mapped = mapColorToLuxuryLight(hex, true, false);
                    updated.replace(hex, mapped, Qt::CaseInsensitive);
                    detectedBg = QColor(mapped);
                    hasBg = true;
                }
                val = updated;
            }
        } else if (prop.startsWith("border") || prop == "gridline-color") {
            if (val.contains("rgba(", Qt::CaseInsensitive)) {
                val.replace("rgba(103,232,249,0.28)", "rgba(197,162,93,0.45)", Qt::CaseInsensitive);
            } else {
                QRegularExpressionMatchIterator it = hexRe.globalMatch(val);
                QString updated = val;
                while (it.hasNext()) {
                    const QString hex = it.next().captured(0);
                    updated.replace(hex, mapColorToLuxuryLight(hex, false, true),
                                    Qt::CaseInsensitive);
                }
                val = updated;
            }
        } else if (prop == "selection-background-color") {
            val = "#EFE4CE";
        } else if (prop == "selection-color") {
            val = "#1A2230";
        } else if (prop == "alternate-background-color") {
            val = "#FAF7F2";
        }
        processed.append(prop + ": " + val);
    }

    // Second pass: ensure EVERY color declaration has crisp contrast against its block's background!
    const bool bgIsDarkOrSaturated = hasBg && !hasTransparentBg && detectedBg.isValid() &&
                                     srgbLuminance(detectedBg) < 0.62;
    for (const QString &d : processed) {
        const int colon = d.indexOf(':');
        if (colon < 0) {
            out.append(d);
            continue;
        }
        const QString prop = d.left(colon).trimmed().toLower();
        QString val = d.mid(colon + 1).trimmed();
        if (prop == "color") {
            if (bgIsDarkOrSaturated) {
                val = "#FFFFFF";
            } else if (val.startsWith('#') && val.size() == 7) {
                QString mapped = mapColorToLuxuryLight(val, false, false);
                QColor mc(mapped);
                if (mc.isValid() && srgbLuminance(mc) > 0.72)
                    mapped = isButtonOrHeader ? "#1A2230" : "#1A2230";
                val = mapped;
            } else if (val.compare("white", Qt::CaseInsensitive) == 0 && !bgIsDarkOrSaturated) {
                val = "#1A2230";
            }
        }
        out.append(prop + ": " + val);
    }
    return out.join("; ") + ";";
}

static QString transformStyleToLuxuryLight(const QString &css, QWidget *widget)
{
    if (css.trimmed().isEmpty())
        return css;
    const bool isButtonLike = qobject_cast<const QPushButton *>(widget) != nullptr;
    const bool isLabelLike = qobject_cast<const QLabel *>(widget) != nullptr;
    const bool isPlainContainer = widget &&
        !isButtonLike && !isLabelLike &&
        (QByteArray(widget->metaObject()->className()) == "QWidget");

    // Inline declaration list with no braces
    if (!css.contains('{')) {
        const QString body = transformCssBlockToLight(css, isButtonLike);
        if (isPlainContainer) {
            widget->setProperty("lxContainer", true);
            return "QWidget[lxContainer=\"true\"] { " + body + " }";
        }
        return body;
    }

    // Block-based stylesheet (e.g., "QFrame { ... } QFrame:hover { ... }")
    QString result;
    int pos = 0;
    while (pos < css.size()) {
        const int open = css.indexOf('{', pos);
        if (open < 0) {
            result += css.mid(pos);
            break;
        }
        const int close = css.indexOf('}', open + 1);
        if (close < 0) {
            result += css.mid(pos);
            break;
        }
        const QString selector = css.mid(pos, open - pos);
        const QString body = css.mid(open + 1, close - open - 1);
        const bool selBtn = selector.contains("PushButton", Qt::CaseInsensitive) ||
                            selector.contains("HeaderView", Qt::CaseInsensitive) ||
                            isButtonLike;
        result += selector + "{ " + transformCssBlockToLight(body, selBtn) + " }";
        pos = close + 1;
    }
    return result;
}

static QString luxuryLightGlobalQss()
{
    return QStringLiteral(R"(
        QMainWindow, QWidget {
            background: #F6F2EB;
            color: #1A2230;
            font-family: "Segoe UI", sans-serif;
            font-size: 13px;
        }
        QDialog {
            background: #F6F2EB;
            color: #1A2230;
        }
        QMessageBox, QInputDialog {
            background: #FFFFFF;
            color: #1A2230;
        }
        QMessageBox QLabel, QInputDialog QLabel {
            color: #1A2230;
            background: transparent;
            font-size: 13px;
        }
        QLabel {
            color: #1A2230;
            background: transparent;
        }
        QCheckBox {
            color: #1A2230;
            background: transparent;
            spacing: 8px;
        }
        QCheckBox::indicator {
            width: 17px;
            height: 17px;
            border-radius: 4px;
            border: 1px solid #C5B8A0;
            background: #FFFFFF;
        }
        QCheckBox::indicator:checked {
            background: #B8924A;
            border: 1px solid #8A6A2F;
        }
        #Sidebar {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #141923, stop:1 #1D2535);
            border-right: 2px solid #C5A25D;
        }
        #Sidebar QLabel {
            color: #F6F2EB;
            background: transparent;
        }
        #Sidebar QPushButton {
            color: #E7E0D4;
            background: transparent;
            border: 1px solid transparent;
            text-align: left;
            padding: 10px 12px;
            border-radius: 9px;
            font-size: 13px;
            font-weight: 500;
        }
        #Sidebar QPushButton:hover {
            background: rgba(197,162,93,0.18);
            border: 1px solid rgba(212,180,117,0.45);
            color: #F3D999;
        }
        #Sidebar QPushButton:pressed {
            background: rgba(197,162,93,0.30);
            color: #FFFFFF;
        }
        #Sidebar QPushButton[hasUnread="true"] {
            background: #991B1B;
            color: #FFFFFF;
            border: 1px solid #FCA5A5;
            font-weight: 700;
        }
        #Sidebar QPushButton[hasUnread="true"]:hover {
            background: #B91C1C;
            color: #FFFFFF;
        }
        QLineEdit, QTextEdit, QPlainTextEdit, QComboBox, QSpinBox, QDateEdit, QTimeEdit {
            background: #FFFFFF;
            color: #1A2230;
            border: 1px solid #D7CCB8;
            border-radius: 9px;
            padding: 8px 12px;
            selection-background-color: #EFE4CE;
            selection-color: #1A2230;
        }
        QLineEdit:focus, QTextEdit:focus, QPlainTextEdit:focus,
        QComboBox:focus, QSpinBox:focus, QDateEdit:focus, QTimeEdit:focus {
            border: 2px solid #B8924A;
            background: #FFFDFA;
        }
        QComboBox::drop-down {
            border: none;
            width: 24px;
        }
        QComboBox QAbstractItemView {
            background: #FFFFFF;
            color: #1A2230;
            border: 1px solid #D7CCB8;
            selection-background-color: #F3EBDC;
            selection-color: #1A2230;
        }
        QTableWidget {
            background: #FFFFFF;
            border: 1px solid #E2D9C9;
            border-radius: 10px;
            gridline-color: #EFEAE1;
            alternate-background-color: #FAF7F2;
            selection-background-color: #F2E8D5;
            selection-color: #1A2230;
            color: #1A2230;
        }
        QHeaderView::section {
            background: #F4EFE6;
            color: #4A3D28;
            border: none;
            border-bottom: 2px solid #C5A25D;
            padding: 11px 10px;
            font-weight: 700;
            font-size: 12px;
        }
        QTableWidget::item {
            padding: 8px 10px;
            border-bottom: 1px solid #F0EAE0;
            color: #1A2230;
        }
        QTableWidget::item:selected {
            background: #EFE4CE;
            color: #1A2230;
        }
        QPushButton {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #C8A55E, stop:1 #A8823B);
            color: #FFFFFF;
            border: 1px solid #967230;
            border-radius: 9px;
            padding: 8px 16px;
            font-weight: 700;
            font-size: 13px;
        }
        QPushButton:hover {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #D4B574, stop:1 #B68F45);
            color: #FFFFFF;
        }
        QPushButton:pressed {
            background: #8A6A2F;
            color: #FFFFFF;
        }
        QPushButton:disabled {
            background: #EAE4DA;
            color: #8A8175;
            border: 1px solid #D8CFC0;
        }
        QPushButton#SecondaryBtn {
            background: #FFFFFF;
            color: #2A3240;
            border: 1px solid #D6CBB8;
        }
        QPushButton#SecondaryBtn:hover {
            background: #F4ECDC;
            border-color: #B8924A;
            color: #6B501F;
        }
        QPushButton#DangerBtn {
            background: #FEF2F2;
            color: #991B1B;
            border: 1px solid #EAB5B5;
        }
        QPushButton#DangerBtn:hover {
            background: #B91C1C;
            color: #FFFFFF;
            border-color: #991B1B;
        }
        QPushButton#SuccessBtn {
            background: #ECFDF5;
            color: #166534;
            border: 1px solid #9AD5B2;
        }
        QPushButton#SuccessBtn:hover {
            background: #15803D;
            color: #FFFFFF;
            border-color: #166534;
        }
        QTabWidget::pane {
            border: 1px solid #DFD5C5;
            border-radius: 12px;
            background: #FFFFFF;
            top: -1px;
        }
        QTabBar::tab {
            background: #EFE9DE;
            color: #4E5868;
            border: 1px solid #DFD5C5;
            border-bottom: none;
            border-top-left-radius: 9px;
            border-top-right-radius: 9px;
            padding: 10px 20px;
            margin-right: 4px;
            font-weight: 600;
            font-size: 13px;
        }
        QTabBar::tab:selected {
            background: #FFFFFF;
            color: #8A6A2F;
            border-bottom: 3px solid #B8924A;
            font-weight: 700;
        }
        QTabBar::tab:hover {
            color: #1A2230;
            background: #F8F4EC;
        }
        QScrollArea {
            border: none;
            background: transparent;
        }
        QScrollBar:vertical {
            background: transparent;
            width: 9px;
            margin: 2px;
        }
        QScrollBar::handle:vertical {
            background: #C9BFA9;
            min-height: 28px;
            border-radius: 4px;
        }
        QScrollBar::handle:vertical:hover {
            background: #B8924A;
        }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }
        QScrollBar:horizontal {
            background: transparent;
            height: 9px;
            margin: 2px;
        }
        QScrollBar::handle:horizontal {
            background: #C9BFA9;
            min-width: 28px;
            border-radius: 4px;
        }
        QScrollBar::handle:horizontal:hover {
            background: #B8924A;
        }
        QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal { width: 0; }
        QToolTip {
            background: #1A2230;
            color: #F6F2EB;
            border: 1px solid #C5A25D;
            padding: 5px 8px;
            border-radius: 6px;
        }
        QCalendarWidget QWidget {
            background: #FFFFFF;
            color: #1A2230;
        }
        QCalendarWidget QAbstractItemView:enabled {
            background: #FFFFFF;
            color: #1A2230;
            selection-background-color: #B8924A;
            selection-color: #FFFFFF;
        }
    )");
}

void MainWindow::applyLightThemeToTree(QWidget *root, bool saveOriginals)
{
    if (!root)
        return;

    const QList<QWidget *> widgets = root->findChildren<QWidget *>();
    auto processOne = [this, saveOriginals](QWidget *w) {
        if (!w || w == themeToggleButton || w == snowfallWidget || w == sidebar)
            return;
        if (sidebar && sidebar->isAncestorOf(w))
            return;
        if (!saveOriginals && w->property("luxuryLightApplied").toBool())
            return;

        const QString currentCss = saveOriginals && widgetStylesheets.contains(w)
            ? widgetStylesheets.value(w)
            : w->styleSheet();
        if (saveOriginals && !widgetStylesheets.contains(w))
            widgetStylesheets.insert(w, currentCss);

        if (!currentCss.isEmpty()) {
            const QString lightCss = transformStyleToLuxuryLight(currentCss, w);
            w->setStyleSheet(lightCss);
        }
        w->setProperty("luxuryLightApplied", true);
    };

    if (qobject_cast<QDialog *>(root)) {
        const QString dlgCss = root->styleSheet();
        if (!dlgCss.isEmpty())
            root->setStyleSheet(transformStyleToLuxuryLight(dlgCss, root));
        else
            root->setStyleSheet("QDialog { background: #F6F2EB; color: #1A2230; }");
    }
    for (QWidget *w : widgets)
        processOne(w);
}

static bool containsDarkThemeToken(const QString &css)
{
    static const QStringList darkTokens = {
        "#061522", "#071827", "#091827", "#0D2033", "#0D2135", "#0D2235",
        "#101F33", "#10283B", "#10283E", "#12304A", "#12324A", "#123B56",
        "#134E68", "#15556F", "#155E75", "#173E63", "#17352F", "#1F3A25",
        "#3A3220", "#4A1717", "#355166", "#26455F", "#1B4259", "#1E3B52",
        "#23455D", "#2A6F97", "#31536B", "#67E8F9", "#63CFFF", "#F4F8FB",
        "#DDEAF2", "#EAFBFF", "#AFC6D5", "#91A9BA", "#F1D58A", "#D6B36A",
        "#D8B76A", "#FFD36A"
    };
    const QString upper = css.toUpper();
    for (const QString &tok : darkTokens) {
        if (upper.contains(tok))
            return true;
    }
    return false;
}

bool MainWindow::eventFilter(QObject *watched, QEvent *event)
{
    if (lightTheme && !inLightStyleTransform) {
        const QEvent::Type t = event->type();
        if (t == QEvent::Show) {
            if (QDialog *dlg = qobject_cast<QDialog *>(watched)) {
                if (dlg->window() == dlg) {
                    inLightStyleTransform = true;
                    applyLightThemeToTree(dlg, false);
                    inLightStyleTransform = false;
                }
            } else if (QWidget *w = qobject_cast<QWidget *>(watched)) {
                if (w->window() && qobject_cast<QDialog *>(w->window()) &&
                    !w->inherits("QMenu") &&
                    !w->inherits("QComboBoxPrivateContainer")) {
                    const QString css = w->styleSheet();
                    if (!css.isEmpty() && containsDarkThemeToken(css)) {
                        const QString lightCss = transformStyleToLuxuryLight(css, w);
                        if (lightCss != css) {
                            inLightStyleTransform = true;
                            w->setStyleSheet(lightCss);
                            inLightStyleTransform = false;
                        }
                        w->setProperty("luxuryLightApplied", true);
                    }
                }
            }
        } else if (t == QEvent::StyleChange) {
            if (QWidget *w = qobject_cast<QWidget *>(watched)) {
                if (w->window() && qobject_cast<QDialog *>(w->window()) &&
                    !w->inherits("QMenu") &&
                    !w->inherits("QComboBoxPrivateContainer")) {
                    const QString css = w->styleSheet();
                    if (!css.isEmpty() && containsDarkThemeToken(css)) {
                        const QString lightCss = transformStyleToLuxuryLight(css, w);
                        if (lightCss != css) {
                            inLightStyleTransform = true;
                            w->setStyleSheet(lightCss);
                            inLightStyleTransform = false;
                        }
                        w->setProperty("luxuryLightApplied", true);
                    }
                }
            }
        }
    }
    return QMainWindow::eventFilter(watched, event);
}

void MainWindow::applyLuxuryLightTheme()
{
    if (!widgetStylesheets.contains(this))
        widgetStylesheets.insert(this, styleSheet());
    setStyleSheet("");

    // Save originals for sidebar & its children + theme button too, so dark mode restores 100% verbatim
    if (themeToggleButton && !widgetStylesheets.contains(themeToggleButton))
        widgetStylesheets.insert(themeToggleButton, themeToggleButton->styleSheet());
    if (sidebar) {
        if (!widgetStylesheets.contains(sidebar))
            widgetStylesheets.insert(sidebar, sidebar->styleSheet());
        for (QWidget *w : sidebar->findChildren<QWidget *>()) {
            if (!widgetStylesheets.contains(w))
                widgetStylesheets.insert(w, w->styleSheet());
        }
    }

    // Apply cohesive global Luxury Ivory & Champagne Gold QSS
    qApp->setStyleSheet(luxuryLightGlobalQss());

    // Smartly transform every main-window widget stylesheet while preserving all geometry & fonts
    applyLightThemeToTree(this, true);

    // ---- Hand-crafted 5-star bespoke overrides for flagship pages ----
    // 1) Sidebar: Deep Velvet Obsidian + Brushed Champagne Gold
    if (sidebar) {
        const QList<QLabel *> sbLabels = sidebar->findChildren<QLabel *>();
        for (QLabel *lbl : sbLabels) {
            if (lbl == sidebarUserName) {
                lbl->setStyleSheet("font-size: 13px; font-weight: 700; color: #F7F3EC; border: none; background: transparent;");
            } else if (lbl == sidebarUserRole) {
                lbl->setStyleSheet("font-size: 11px; color: #DFC07A; font-weight: 700; border: none; background: transparent;");
            } else if (lbl->text() == "H") {
                lbl->setStyleSheet(
                    "background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #D4B475, stop:1 #9F7B38);"
                    "color: #141923; border-radius: 11px; font-size: 20px; font-weight: 800;");
            } else if (lbl->text() == "HOTELHUB") {
                lbl->setStyleSheet("font-size: 15px; font-weight: 800; color: #F7F3EC; letter-spacing: 1.5px; background: transparent;");
            } else if (lbl->text() == "Hospitality Suite") {
                lbl->setStyleSheet("font-size: 11px; color: #C9BFA9; background: transparent;");
            }
        }
        for (QFrame *f : sidebar->findChildren<QFrame *>()) {
            if (qobject_cast<QLabel *>(f))
                continue;
            if (f->height() <= 2) {
                f->setStyleSheet("background: rgba(197,162,93,0.32); border: none;");
            } else {
                f->setStyleSheet(
                    "QFrame { background: #1F2736; border: 1px solid rgba(197,162,93,0.55); border-radius: 12px; }");
            }
        }
        if (logoutButton) {
            logoutButton->setStyleSheet(
                "QPushButton { color: #F5B5B5; background: transparent; border: none;"
                " text-align: left; padding: 10px 12px; border-radius: 9px; font-weight: 600; }"
                "QPushButton:hover { background: #7F1D1D; color: #FFFFFF; }");
        }
    }

    // 2) Login Page: Editorial Alabaster + Obsidian Hero + Champagne Gold Form CTA
    if (QWidget *loginPage = findChild<QWidget *>("LoginPage"))
        loginPage->setStyleSheet("QWidget#LoginPage { background: #F3EEE5; }");
    if (QFrame *loginShell = findChild<QFrame *>("LoginShell"))
        loginShell->setStyleSheet(
            "QFrame#LoginShell { background: #FFFFFF; border-radius: 22px; border: 1px solid #DFD4C0; }");
    if (QFrame *loginHero = findChild<QFrame *>("LoginHero")) {
        loginHero->setStyleSheet(
            "QFrame#LoginHero { background: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
            " stop:0 #141923, stop:0.55 #1F293B, stop:1 #3A2F1B);"
            " border: none; border-top-left-radius: 22px; border-bottom-left-radius: 22px; }");
        for (QFrame *f : loginHero->findChildren<QFrame *>()) {
            if (qobject_cast<QLabel *>(f))
                continue;
            f->setStyleSheet(
                "QFrame { background: rgba(197,162,93,0.14);"
                " border: 1px solid rgba(212,180,117,0.48);"
                " border-left: 3px solid #D4B475; border-radius: 10px; }");
        }
        for (QLabel *lbl : loginHero->findChildren<QLabel *>()) {
            const QString txt = lbl->text();
            if (txt == "HOTELHUB SUITE") {
                lbl->setStyleSheet(
                    "QLabel { background: rgba(197,162,93,0.22); color: #F2D794;"
                    " border: 1px solid #C5A25D; border-radius: 12px;"
                    " padding: 5px 12px; font-size: 11px; font-weight: 700; letter-spacing: 1px; }");
            } else if (txt.contains("chuyên nghiệp")) {
                lbl->setStyleSheet("QLabel { background: transparent; border: none; color: #FFFFFF; font-size: 28px; font-weight: 800; }");
            } else if (txt.contains("Phiên bản")) {
                lbl->setStyleSheet("QLabel { background: transparent; border: none; color: #C9C1B2; font-size: 11px; }");
            } else if (txt.contains("mùa lễ hội")) {
                lbl->setStyleSheet("QLabel { background: transparent; border: none; color: #F7DFA0; font-size: 12px; font-weight: 700; }");
            } else if (txt.contains("Nền tảng")) {
                lbl->setStyleSheet("QLabel { background: transparent; border: none; color: #E2DACB; font-size: 13px; font-weight: 400; }");
            } else {
                lbl->setStyleSheet("QLabel { background: transparent; border: none; color: #F5F0E6; font-size: 13px; font-weight: 500; }");
            }
        }
    }
    if (QWidget *loginForm = findChild<QWidget *>("LoginForm")) {
        loginForm->setStyleSheet(
            "QWidget#LoginForm { background: #FFFFFF; border-top-right-radius: 22px; border-bottom-right-radius: 22px; }");
        for (QLabel *lbl : loginForm->findChildren<QLabel *>()) {
            if (lbl->text().contains("Đăng nhập hệ thống"))
                lbl->setStyleSheet("font-size: 24px; font-weight: 800; color: #1A2230; background: transparent;");
            else if (lbl->text().contains("Nhập tài khoản"))
                lbl->setStyleSheet("color: #566071; font-size: 13px; background: transparent;");
            else
                lbl->setStyleSheet("font-weight: 700; color: #2D3645; font-size: 13px; background: transparent;");
        }
        for (QPushButton *btn : loginForm->findChildren<QPushButton *>()) {
            if (btn->objectName() == "SecondaryBtn") {
                btn->setStyleSheet(
                    "QPushButton { background: #FAF7F2; color: #1A2230; border: 1px solid #D7CCB8;"
                    " border-radius: 10px; font-size: 13px; font-weight: 600; }"
                    "QPushButton:hover { background: #F3EBDC; border-color: #B8924A; color: #6B501F; }");
            } else {
                btn->setStyleSheet(
                    "QPushButton { background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #C8A55E, stop:1 #A47E38);"
                    " color: #FFFFFF; border: none; border-radius: 10px; font-size: 14px; font-weight: 700; }"
                    "QPushButton:hover { background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #D4B574, stop:1 #B68F45); }"
                    "QPushButton:pressed { background: #8A6A2F; }");
            }
        }
    }

    // 3) Customer Portal Hero: Deep Velvet Obsidian & Champagne Gold Banner
    if (QWidget *custPage = findChild<QWidget *>("CustomerPortalPage")) {
        custPage->setStyleSheet("QWidget#CustomerPortalPage { background: #F6F2EB; }");
        for (QScrollArea *sa : custPage->findChildren<QScrollArea *>()) {
            sa->setStyleSheet("QScrollArea { border: none; background: #F6F2EB; }");
            if (sa->widget()) {
                sa->widget()->setProperty("lxContainer", true);
                sa->widget()->setStyleSheet("QWidget[lxContainer=\"true\"] { background: #F6F2EB; }");
            }
        }
    }
    if (QFrame *custHero = findChild<QFrame *>("CustomerHero")) {
        custHero->setStyleSheet(
            "QFrame#CustomerHero { background: qlineargradient(x1:0, y1:0, x2:1, y2:0,"
            " stop:0 #151B26, stop:0.58 #232E42, stop:1 #6B5123);"
            " border: 1px solid #C5A25D; border-radius: 16px; }");
        if (QLabel *t = custHero->findChild<QLabel *>("CustomerHeroTitle"))
            t->setStyleSheet("QLabel { color: #FFFFFF; font-size: 22px; font-weight: 800; background: transparent; border: none; }");
        if (QLabel *s = custHero->findChild<QLabel *>("CustomerHeroSession"))
            s->setStyleSheet("QLabel { color: #E8D9BC; font-size: 13px; background: transparent; border: none; }");
        for (QFrame *mini : custHero->findChildren<QFrame *>("CustomerMiniStat")) {
            mini->setStyleSheet(
                "QFrame#CustomerMiniStat { background: rgba(255,255,255,0.12); border: 1px solid rgba(223,192,122,0.45); border-radius: 12px; }");
        }
        for (QLabel *v : custHero->findChildren<QLabel *>("CustomerMiniValue"))
            v->setStyleSheet("QLabel { color: #FFFFFF; font-size: 20px; font-weight: 800; background: transparent; border: none; }");
        for (QLabel *l : custHero->findChildren<QLabel *>("CustomerMiniLabel"))
            l->setStyleSheet("QLabel { color: #E8D9BC; font-size: 11px; background: transparent; border: none; }");
    }
    for (QFrame *card : findChildren<QFrame *>("CustomerActionCard")) {
        card->setStyleSheet(
            "QFrame#CustomerActionCard { background: #FFFFFF; border: 1px solid #E3DACB; border-radius: 14px; }"
            "QFrame#CustomerActionCard:hover { border: 2px solid #B8924A; background: #FFFDFA; }");
        if (QLabel *t = card->findChild<QLabel *>("CustomerActionTitle"))
            t->setStyleSheet("font-size: 15px; font-weight: 700; color: #1A2230; border: none; background: transparent;");
        if (QLabel *d = card->findChild<QLabel *>("CustomerActionDesc"))
            d->setStyleSheet("font-size: 12px; color: #596375; border: none; background: transparent;");
        for (QPushButton *b : card->findChildren<QPushButton *>()) {
            if (b == customerCareButton)
                continue; // Handled below by updateSupportUnreadBadge()
            if (b->text().contains("Đặt phòng ngay")) {
                b->setStyleSheet(
                    "QPushButton { background: #1A2230; color: #FFFFFF; border: none;"
                    " border-radius: 8px; font-weight: 700; padding: 6px 14px; }"
                    "QPushButton:hover { background: #B8924A; color: #FFFFFF; }");
            } else if (b->text().contains("Mở menu dịch vụ")) {
                b->setStyleSheet(
                    "QPushButton { background: #B45309; color: #FFFFFF; border: none;"
                    " border-radius: 8px; font-weight: 700; padding: 6px 14px; }"
                    "QPushButton:hover { background: #92400E; color: #FFFFFF; }");
            } else {
                b->setStyleSheet(
                    "QPushButton { background: #F5EFE4; color: #2D3645; border: 1px solid #DFD4C0;"
                    " border-radius: 8px; font-weight: 600; padding: 6px 14px; }"
                    "QPushButton:hover { background: #B8924A; color: #FFFFFF; border-color: #9F7B38; }");
            }
        }
    }

    // 4) Subtle luxury typography on Dashboard & Employee KPI labels (keep numbers deep obsidian)
    for (QLabel *val : {hotelCardValue, roomCardValue, customerCardValue, bookingCardValue,
                        checkedInCardValue, checkedOutCardValue, serviceCardValue,
                        serviceConfirmedCardValue, totalRevenueCardValue,
                        checkoutReceivableCardValue, paidServiceCardValue}) {
        if (!val) continue;
        const bool isRev = (val == totalRevenueCardValue ||
                            val == checkoutReceivableCardValue ||
                            val == paidServiceCardValue);
        val->setStyleSheet(QString(
            "color: %1; font-size: %2px; font-weight: 800; border: none; background: transparent;")
                               .arg(val == totalRevenueCardValue ? "#8A6A2F" : "#141A24")
                               .arg(isRev ? 20 : 24));
    }

    // 5) Unread alert banners keep crisp crimson-on-rose luxury warning look
    for (QWidget *banner : {employeeUnreadBanner, customerUnreadBanner}) {
        if (!banner) continue;
        banner->setStyleSheet(
            "QFrame { background: #FEF2F2; border: 2px solid #DC2626; border-radius: 12px; }");
        for (QLabel *l : banner->findChildren<QLabel *>())
            l->setStyleSheet("color: #991B1B; font-size: 14px; font-weight: 700; border: none; background: transparent;");
        for (QPushButton *b : banner->findChildren<QPushButton *>())
            b->setStyleSheet(
                "QPushButton { background: #DC2626; color: #FFFFFF; border: none; border-radius: 8px;"
                " padding: 8px 16px; font-weight: 700; }"
                "QPushButton:hover { background: #B91C1C; }");
    }

    // 5) Executive Light Mode Chart
    if (RevenueChartWidget *chart = dynamic_cast<RevenueChartWidget *>(revenueChart))
        chart->setLightMode(true);

    // 6) Luxury Sun Toggle Button
    if (themeToggleButton) {
        themeToggleButton->setText(QChar(0x2600));
        themeToggleButton->setStyleSheet(
            "QPushButton#ThemeToggleButton { background: #FFFFFF; color: #A67E32;"
            " border: 2px solid #C5A25D; border-radius: 21px; font-size: 20px; padding: 0; }"
            "QPushButton#ThemeToggleButton:hover { background: #FBF4E4; color: #8A6A2F; }");
        themeToggleButton->setToolTip("Chuyển sang chế độ tối");
        themeToggleButton->raise();
    }

    if (snowfallWidget)
        snowfallWidget->hide();

    loadBookings();
    loadServiceRequests();
    updateSupportUnreadBadge();
}

void MainWindow::restoreDarkTheme()
{
    qApp->setStyleSheet("");
    setStyleSheet(widgetStylesheets.value(this));
    for (auto it = widgetStylesheets.cbegin(); it != widgetStylesheets.cend(); ++it) {
        if (it.key() && it.key() != this) {
            it.key()->setProperty("luxuryLightApplied", false);
            it.key()->setProperty("lxContainer", false);
            it.key()->setStyleSheet(it.value());
        }
    }
    if (RevenueChartWidget *chart = dynamic_cast<RevenueChartWidget *>(revenueChart))
        chart->setLightMode(false);
    if (themeToggleButton) {
        themeToggleButton->setText(QChar(0x263E));
        themeToggleButton->setToolTip("Chuyen sang che do sang");
    }
    if (snowfallWidget)
        snowfallWidget->show();
    if (snowfallWidget)
        snowfallWidget->raise();
    if (themeToggleButton)
        themeToggleButton->raise();

    loadBookings();
    loadServiceRequests();
    updateSupportUnreadBadge();
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);
    if (themeToggleButton)
        themeToggleButton->move(width() - 58, 14);
}

void MainWindow::toggleTheme()
{
    lightTheme = !lightTheme;
    if (lightTheme)
        applyLuxuryLightTheme();
    else
        restoreDarkTheme();
}

QWidget *MainWindow::createSidebar()
{
    QWidget *sb = new QWidget;
    sb->setObjectName("Sidebar");
    sb->setFixedWidth(250);
    QVBoxLayout *layout = new QVBoxLayout(sb);
    layout->setContentsMargins(16, 20, 16, 16);
    layout->setSpacing(6);

    // Brand block
    QHBoxLayout *brandRow = new QHBoxLayout;
    QLabel *brandIcon = new QLabel("H");
    brandIcon->setFixedSize(40, 40);
    brandIcon->setAlignment(Qt::AlignCenter);
    brandIcon->setStyleSheet(
        "background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #0F766E, stop:1 #22D3EE);"
        "color: #FFFFFF; border-radius: 11px; font-size: 20px; font-weight: 800;");
    QVBoxLayout *brandTextCol = new QVBoxLayout;
    brandTextCol->setSpacing(1);
    QLabel *logo = new QLabel("HOTELHUB");
    logo->setStyleSheet("font-size: 15px; font-weight: 800; color: #F4F8FB; letter-spacing: 1px;");
    QLabel *logoSub = new QLabel("Hospitality Suite");
    logoSub->setStyleSheet("font-size: 11px; color: #F4F8FB;");
    brandTextCol->addWidget(logo);
    brandTextCol->addWidget(logoSub);
    brandRow->addWidget(brandIcon);
    brandRow->addSpacing(8);
    brandRow->addLayout(brandTextCol);
    brandRow->addStretch();
    layout->addLayout(brandRow);
    layout->addSpacing(12);

    // Active account card
    QFrame *profileCard = new QFrame;
    profileCard->setStyleSheet(
        "QFrame { background: #12324A; border: 1px solid #31536B; border-radius: 12px; }");
    QVBoxLayout *pl = new QVBoxLayout(profileCard);
    pl->setContentsMargins(12, 10, 12, 10);
    pl->setSpacing(2);
    sidebarUserName = new QLabel("Chưa đăng nhập");
    sidebarUserName->setStyleSheet("font-size: 13px; font-weight: 700; color: #F4F8FB; border: none;");
    sidebarUserRole = new QLabel("Khách");
    sidebarUserRole->setStyleSheet("font-size: 11px; color: #F4F8FB; font-weight: 700; border: none;");
    pl->addWidget(sidebarUserName);
    pl->addWidget(sidebarUserRole);
    layout->addWidget(profileCard);
    layout->addSpacing(10);

    auto addNav = [layout](const QString &text) {
        QPushButton *button = new QPushButton(text);
        button->setMinimumHeight(42);
        button->setCursor(Qt::PointingHandCursor);
        layout->addWidget(button);
        return button;
    };

    QPushButton *dashboard = addNav("  01   Tổng quan");
    QPushButton *hotels = addNav("  02   Khách sạn");
    QPushButton *rooms = addNav("  03   Phòng");
    QPushButton *customers = addNav("  04   Khách hàng");
    QPushButton *bookings = addNav("  05   Đặt phòng");
    QPushButton *reviews = addNav("  06   Đánh giá");
    QPushButton *services = addNav("  07   Dịch vụ");
    employeeNavButton = addNav("  08   Khu vực nhân viên");
    QPushButton *serveQueue = addNav("  09   Phục vụ hàng đợi");
    customerPortalButton = addNav("  10   Khu vực khách hàng");
    customerPortalButton->setVisible(false);

    connect(dashboard, &QPushButton::clicked, this, &MainWindow::showDashboard);
    connect(hotels, &QPushButton::clicked, this, &MainWindow::showHotels);
    connect(rooms, &QPushButton::clicked, this, &MainWindow::showRooms);
    connect(customers, &QPushButton::clicked, this, &MainWindow::showCustomers);
    connect(bookings, &QPushButton::clicked, this, &MainWindow::showBookings);
    connect(reviews, &QPushButton::clicked, this, &MainWindow::showReviews);
    connect(services, &QPushButton::clicked, this, &MainWindow::showServices);
    connect(employeeNavButton, &QPushButton::clicked, this, &MainWindow::showEmployeePortal);
    connect(serveQueue, &QPushButton::clicked, this, &MainWindow::serveNextCustomer);
    connect(customerPortalButton, &QPushButton::clicked,
            this, &MainWindow::showCustomerPortal);
    adminNavButtons = {dashboard, hotels, rooms, customers, bookings, reviews, services};
    employeeNavButtons = {employeeNavButton, serveQueue};

    layout->addStretch();
    QFrame *divider = new QFrame;
    divider->setFixedHeight(1);
    divider->setStyleSheet("background: #1E293B;");
    layout->addWidget(divider);
    layout->addSpacing(4);
    refreshButton = addNav("  Làm mới dữ liệu");
    connect(refreshButton, &QPushButton::clicked, this, &MainWindow::refreshAll);
    logoutButton = addNav("  Đăng xuất");
    logoutButton->setStyleSheet(
        "QPushButton { color: #FCA5A5; background: transparent; border: none;"
        " text-align: left; padding: 10px 14px; border-radius: 10px; font-weight: 600; }"
        "QPushButton:hover { background: #450A0A; color: #FECACA; }");
    connect(logoutButton, &QPushButton::clicked, this, &MainWindow::logoutCustomer);
    return sb;
}

QWidget *MainWindow::createLoginPage()
{
    QWidget *page = new QWidget;
    page->setObjectName("LoginPage");
    page->setStyleSheet("background: #071827;");
    QVBoxLayout *outer = new QVBoxLayout(page);
    outer->setContentsMargins(28, 20, 28, 28);
    outer->setSpacing(10);

    QHBoxLayout *shellRow = new QHBoxLayout;
    shellRow->addStretch();

    QFrame *shell = new QFrame;
    shell->setMaximumWidth(960);
    shell->setMinimumWidth(780);
    shell->setMaximumHeight(560);
    shell->setStyleSheet(
        "QFrame#LoginShell { background: #061522; border-radius: 20px; border: 1px solid #31536B; }");
    shell->setObjectName("LoginShell");
    QHBoxLayout *shellLayout = new QHBoxLayout(shell);
    shellLayout->setContentsMargins(0, 0, 0, 0);
    shellLayout->setSpacing(0);

    // Left hero branding panel
    QFrame *hero = new QFrame;
    hero->setObjectName("LoginHero");
    hero->setMinimumWidth(380);
    hero->setStyleSheet(
        "QFrame { background: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
        " stop:0 #071827, stop:0.58 #0D2235, stop:1 #173E63);"
        " border-top-left-radius: 20px; border-bottom-left-radius: 20px; }");
    QVBoxLayout *hl = new QVBoxLayout(hero);
    hl->setContentsMargins(40, 46, 36, 42);
    hl->setSpacing(14);

    QLabel *badge = new QLabel("HOTELHUB SUITE");
    badge->setStyleSheet(
        "background: rgba(15,118,110,0.35); color: #67E8F9; border: 1px solid #67E8F9; border-radius: 12px;"
        "padding: 5px 12px; font-size: 11px; font-weight: 700; letter-spacing: 1px;");
    badge->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

    QLabel *heroTitle = new QLabel("Quản lý khách sạn\nchuyên nghiệp &\nhiện đại.");
    heroTitle->setStyleSheet(
        "background: transparent; color: #F4F8FB; font-size: 28px; font-weight: 800;");
    QLabel *heroSub = new QLabel(
        "Nền tảng tích hợp đặt phòng đa lựa chọn, gọi đồ ăn & tiện ích "
        "theo menu trực quan và nhắn tin CSKH thời gian thực.");
    heroSub->setWordWrap(true);
    heroSub->setStyleSheet(
        "background: transparent; color: #F4F8FB; font-size: 13px;");

    hl->addWidget(badge);
    hl->addSpacing(8);
    hl->addWidget(heroTitle);
    hl->addWidget(heroSub);
    hl->addSpacing(14);

    for (const QString feature : {
             "✓  Hiển thị & chọn nhiều phòng / dịch vụ cùng lúc",
             "✓  Menu đồ dùng & nước uống có giá + nút tăng/giảm",
             "✓  Thông báo tin nhắn khách hàng rõ nét tức thì"
         }) {
        QLabel *fl = new QLabel(feature);
        fl->setStyleSheet("background: transparent; color: #F4F8FB; font-size: 13px; font-weight: 500;");
        hl->addWidget(fl);
    }
    hl->addSpacing(8);

    QFrame *festiveLine = new QFrame(hero);
    festiveLine->setFixedHeight(44);
    festiveLine->setStyleSheet(
        "QFrame { background: rgba(103,232,249,0.07);"
        " border: 1px solid rgba(103,232,249,0.28);"
        " border-left: 3px solid #D6B36A;"
        " border-radius: 10px; }");
    QHBoxLayout *festiveLayout = new QHBoxLayout(festiveLine);
    festiveLayout->setContentsMargins(14, 8, 14, 8);
    QLabel *festiveText = new QLabel("✦  Không khí mùa lễ hội  •  tuyết rơi nhẹ  ✦");
    festiveText->setStyleSheet(
        "color: #EAFBFF; font-size: 12px; font-weight: 700;"
        " background: transparent; border: none;");
    festiveLayout->addWidget(festiveText);
    hl->addWidget(festiveLine);
    hl->addStretch();

    QLabel *ver = new QLabel("Phiên bản Desktop • Qt 6");
    ver->setStyleSheet("background: transparent; color: #91A9BA; font-size: 11px;");
    hl->addWidget(ver);

    // Right sign-in form panel
    QWidget *formPanel = new QWidget;
    formPanel->setObjectName("LoginForm");
    formPanel->setStyleSheet(
        "background: #061522;"
        "border-top-right-radius: 20px;"
        "border-bottom-right-radius: 20px;");
    QVBoxLayout *fl = new QVBoxLayout(formPanel);
    fl->setContentsMargins(46, 52, 46, 46);
    fl->setSpacing(12);

    QLabel *title = new QLabel("Đăng nhập hệ thống");
    title->setStyleSheet("font-size: 24px; font-weight: 800; color: #F4F8FB; background: transparent;");
    QLabel *description = new QLabel("Nhập tài khoản để tự động vào đúng khu vực (Quản trị / Nhân viên / Khách hàng).");
    description->setWordWrap(true);
    description->setStyleSheet("color: #F4F8FB; font-size: 13px; background: transparent;");

    QLabel *userLbl = new QLabel("Tài khoản");
    userLbl->setStyleSheet("font-weight: 600; color: #F4F8FB; background: transparent;");
    loginUsernameEdit = new QLineEdit;
    loginUsernameEdit->setPlaceholderText("Ví dụ: admin, nhanvien, customer...");
    loginUsernameEdit->setMinimumHeight(44);

    QLabel *passLbl = new QLabel("Mật khẩu");
    passLbl->setStyleSheet("font-weight: 600; color: #F4F8FB; background: transparent;");
    loginPasswordEdit = new QLineEdit;
    loginPasswordEdit->setPlaceholderText("Nhập mật khẩu");
    loginPasswordEdit->setEchoMode(QLineEdit::Password);
    loginPasswordEdit->setMinimumHeight(44);

    QPushButton *loginButton = new QPushButton("Đăng nhập ngay");
    loginButton->setMinimumHeight(46);
    loginButton->setCursor(Qt::PointingHandCursor);
    loginButton->setStyleSheet(
        "QPushButton { background: #D6B36A; color: #061522; border-radius: 10px;"
        " font-size: 14px; font-weight: 700; }"
        "QPushButton:hover { background: #D8B76A; }"
        "QPushButton:pressed { background: #A97832; }");

    QPushButton *customerRegister = new QPushButton("Tạo tài khoản khách hàng mới");
    customerRegister->setObjectName("SecondaryBtn");
    customerRegister->setMinimumHeight(42);
    customerRegister->setCursor(Qt::PointingHandCursor);

    fl->addStretch();
    fl->addWidget(title);
    fl->addWidget(description);
    fl->addSpacing(8);
    fl->addWidget(userLbl);
    fl->addWidget(loginUsernameEdit);
    fl->addWidget(passLbl);
    fl->addWidget(loginPasswordEdit);
    fl->addSpacing(6);
    fl->addWidget(loginButton);
    fl->addWidget(customerRegister);
    fl->addSpacing(8);
    fl->addStretch();

    shellLayout->addWidget(hero, 5);
    shellLayout->addWidget(formPanel, 6);
    shellRow->addWidget(shell);
    shellRow->addStretch();
    outer->addLayout(shellRow, 1);

    connect(loginButton, &QPushButton::clicked, this, &MainWindow::loginUnified);
    connect(loginPasswordEdit, &QLineEdit::returnPressed,
            this, &MainWindow::loginUnified);
    connect(customerRegister, &QPushButton::clicked, this, &MainWindow::registerCustomer);
    return page;
}

QWidget *MainWindow::createDashboard()
{
    QWidget *page = new QWidget;
    QVBoxLayout *layout = new QVBoxLayout(page);
    layout->setContentsMargins(28, 22, 28, 22);
    layout->setSpacing(16);

    QHBoxLayout *top = new QHBoxLayout;
    QVBoxLayout *titleCol = new QVBoxLayout;
    titleCol->setSpacing(2);
    QLabel *title = new QLabel("Bảng điều khiển tổng quan");
    title->setStyleSheet("font-size: 22px; font-weight: 800; color: #F4F8FB;");
    QLabel *sub = new QLabel("Theo dõi hiệu suất khách sạn, đặt phòng, dịch vụ và doanh thu");
    sub->setStyleSheet("color: #F4F8FB; font-size: 13px;");
    titleCol->addWidget(title);
    titleCol->addWidget(sub);

    searchEdit = new QLineEdit;
    searchEdit->setPlaceholderText("Tìm kiếm nhanh trên tất cả bảng...");
    searchEdit->setFixedHeight(40);
    searchEdit->setFixedWidth(300);
    connect(searchEdit, &QLineEdit::textChanged, this, &MainWindow::filterTables);

    top->addLayout(titleCol);
    top->addStretch();
    top->addWidget(searchEdit);
    layout->addLayout(top);

    auto makeStatCard = [](const QString &titleText, QLabel **valueOut,
                           const QString &accentColor, const QString &iconText,
                           const QString &iconBg, bool large) -> QWidget * {
        QFrame *card = new QFrame;
        card->setMinimumHeight(large ? 104 : 92);
        card->setStyleSheet(QString(
            "QFrame { background: #0D2235; border: 1px solid #31536B;"
            " border-top: 3px solid %1; border-radius: 13px; }").arg(accentColor));
        QVBoxLayout *cl = new QVBoxLayout(card);
        cl->setContentsMargins(16, 12, 16, 12);
        cl->setSpacing(6);
        QHBoxLayout *headerRow = new QHBoxLayout;
        QLabel *label = new QLabel(titleText);
        label->setStyleSheet("color: #F4F8FB; font-size: 11px; font-weight: 700; border: none; background: transparent;");
        QLabel *iconLbl = new QLabel(iconText);
        iconLbl->setFixedSize(28, 28);
        iconLbl->setAlignment(Qt::AlignCenter);
        iconLbl->setStyleSheet(QString(
            "background: %1; color: %2; border-radius: 8px; font-size: 14px; border: none;")
                                   .arg(iconBg, accentColor));
        headerRow->addWidget(label);
        headerRow->addStretch();
        headerRow->addWidget(iconLbl);

        QLabel *value = new QLabel("0");
        value->setStyleSheet(QString(
            "color: #F4F8FB; font-size: %1px; font-weight: 800; border: none; background: transparent;")
                                 .arg(large ? 20 : 24));
        cl->addLayout(headerRow);
        cl->addWidget(value);
        *valueOut = value;
        return card;
    };

    // Operational KPI grid (2 rows x 4 columns)
    QGridLayout *opsGrid = new QGridLayout;
    opsGrid->setHorizontalSpacing(14);
    opsGrid->setVerticalSpacing(12);
    opsGrid->addWidget(makeStatCard("KHÁCH SẠN", &hotelCardValue, "#67E8F9", "KS", "#173E63", false), 0, 0);
    opsGrid->addWidget(makeStatCard("PHÒNG", &roomCardValue, "#22D3EE", "P", "#173E63", false), 0, 1);
    opsGrid->addWidget(makeStatCard("KHÁCH HÀNG", &customerCardValue, "#D6B36A", "KH", "#3A3220", false), 0, 2);
    opsGrid->addWidget(makeStatCard("LƯỢT ĐẶT PHÒNG", &bookingCardValue, "#67E8F9", "DP", "#173E63", false), 0, 3);
    opsGrid->addWidget(makeStatCard("ĐANG LƯU TRÚ", &checkedInCardValue, "#22D3EE", "LT", "#173E63", false), 1, 0);
    opsGrid->addWidget(makeStatCard("ĐÃ CHECK-OUT", &checkedOutCardValue, "#6EE7B7", "CO", "#17352F", false), 1, 1);
    opsGrid->addWidget(makeStatCard("DỊCH VỤ HOẠT ĐỘNG", &serviceCardValue, "#D6B36A", "DV", "#3A3220", false), 1, 2);
    opsGrid->addWidget(makeStatCard("DV ĐÃ XÁC NHẬN", &serviceConfirmedCardValue, "#67E8F9", "OK", "#173E63", false), 1, 3);
    layout->addLayout(opsGrid);

    // Revenue highlight row (3 columns)
    QGridLayout *revGrid = new QGridLayout;
    revGrid->setHorizontalSpacing(14);
    revGrid->addWidget(makeStatCard("TỔNG DOANH THU", &totalRevenueCardValue, "#67E8F9", "VND", "#173E63", true), 0, 0);
    revGrid->addWidget(makeStatCard("DOANH THU PHÒNG (CHECK-OUT)", &checkoutReceivableCardValue, "#6EE7B7", "P", "#17352F", true), 0, 1);
    revGrid->addWidget(makeStatCard("DOANH THU DỊCH VỤ HOÀN THÀNH", &paidServiceCardValue, "#D6B36A", "DV", "#3A3220", true), 0, 2);
    layout->addLayout(revGrid);

    revenueChart = new RevenueChartWidget;
    layout->addWidget(revenueChart, 1);
    return page;
}

QWidget *MainWindow::createCustomerPortalPage()
{
    QWidget *page = new QWidget;
    page->setObjectName("CustomerPortalPage");
    page->setStyleSheet("background: #061522;");
    QVBoxLayout *outer = new QVBoxLayout(page);
    outer->setContentsMargins(0, 0, 0, 0);

    QScrollArea *scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setStyleSheet("QScrollArea { border: none; background: #061522; }");
    QWidget *content = new QWidget;
    content->setStyleSheet("background: #061522;");
    QVBoxLayout *layout = new QVBoxLayout(content);
    layout->setContentsMargins(28, 22, 28, 24);
    layout->setSpacing(18);

    // Welcome Header Card
    QFrame *hero = new QFrame;
    hero->setObjectName("CustomerHero");
    hero->setStyleSheet(
        "QFrame { background: qlineargradient(x1:0, y1:0, x2:1, y2:0,"
        " stop:0 #17120A, stop:0.55 #173E63, stop:1 #5A451F);"
        " border: 1px solid #A8843D; border-radius: 16px; }");
    QHBoxLayout *heroLayout = new QHBoxLayout(hero);
    heroLayout->setContentsMargins(24, 18, 24, 18);
    heroLayout->setSpacing(16);

    QVBoxLayout *welcomeCol = new QVBoxLayout;
    welcomeCol->setSpacing(4);
    QLabel *customerTitle = new QLabel("Khu vực khách hàng");
    customerTitle->setObjectName("CustomerHeroTitle");
    customerTitle->setStyleSheet("color: #F4F8FB; font-size: 22px; font-weight: 800; background: transparent;");
    customerSessionLabel = new QLabel("Chưa đăng nhập");
    customerSessionLabel->setObjectName("CustomerHeroSession");
    customerSessionLabel->setStyleSheet("color: #F4F8FB; font-size: 13px; background: transparent;");
    welcomeCol->addWidget(customerTitle);
    welcomeCol->addWidget(customerSessionLabel);
    heroLayout->addLayout(welcomeCol);
    heroLayout->addStretch();

    auto makeMiniStat = [](const QString &lbl, QLabel **out) -> QWidget * {
        QFrame *f = new QFrame;
        f->setObjectName("CustomerMiniStat");
        f->setStyleSheet("QFrame { background: #12324A; border: 1px solid #31536B; border-radius: 12px; }");
        f->setMinimumWidth(112);
        QVBoxLayout *vl = new QVBoxLayout(f);
        vl->setContentsMargins(14, 10, 14, 10);
        vl->setSpacing(2);
        QLabel *v = new QLabel("0");
        v->setObjectName("CustomerMiniValue");
        v->setStyleSheet("color: #F4F8FB; font-size: 20px; font-weight: 800; background: transparent;");
        QLabel *t = new QLabel(lbl);
        t->setObjectName("CustomerMiniLabel");
        t->setStyleSheet("color: #F4F8FB; font-size: 11px; background: transparent;");
        vl->addWidget(v);
        vl->addWidget(t);
        *out = v;
        return f;
    };
    heroLayout->addWidget(makeMiniStat("Đang lưu trú", &custStayCountValue));
    heroLayout->addWidget(makeMiniStat("DV đang xử lý", &custServiceCountValue));
    heroLayout->addWidget(makeMiniStat("Tin nhắn mới", &custUnreadMsgValue));
    layout->addWidget(hero);

    // Prominent unread notification banner for Customer
    customerUnreadBanner = new QFrame;
    customerUnreadBanner->setVisible(false);
    customerUnreadBanner->setStyleSheet(
        "QFrame { background: #FEF2F2; border: 2px solid #DC2626; border-radius: 12px; }");
    QHBoxLayout *cbLayout = new QHBoxLayout(customerUnreadBanner);
    cbLayout->setContentsMargins(16, 12, 16, 12);
    customerUnreadBannerLabel = new QLabel("Bạn có tin nhắn mới từ lễ tân!");
    customerUnreadBannerLabel->setStyleSheet(
        "color: #991B1B; font-size: 14px; font-weight: 700; border: none; background: transparent;");
    QPushButton *openCustChat = new QPushButton("Xem tin nhắn ngay");
    openCustChat->setCursor(Qt::PointingHandCursor);
    openCustChat->setStyleSheet(
        "QPushButton { background: #DC2626; color: #F4F8FB; border-radius: 8px; padding: 8px 16px; font-weight: 700; }"
        "QPushButton:hover { background: #B91C1C; }");
    connect(openCustChat, &QPushButton::clicked, this, &MainWindow::customerCare);
    cbLayout->addWidget(customerUnreadBannerLabel);
    cbLayout->addStretch();
    cbLayout->addWidget(openCustChat);
    layout->addWidget(customerUnreadBanner);

    auto makeSectionTitle = [](const QString &t) {
        QLabel *l = new QLabel(t);
        l->setStyleSheet("font-size: 14px; font-weight: 700; color: #F4F8FB; margin-top: 4px;");
        return l;
    };

    auto makeActionCard = [](const QString &icon, const QString &iconBg, const QString &iconFg,
                             const QString &titleText, const QString &desc,
                             QPushButton **btnOut = nullptr) -> QFrame * {
        QFrame *card = new QFrame;
        card->setObjectName("CustomerActionCard");
        card->setMinimumHeight(138);
        card->setStyleSheet(
            "QFrame { background: #101F33; border: 1px solid #2A6F97; border-radius: 14px; }"
            "QFrame:hover { border: 2px solid #63CFFF; }");
        QVBoxLayout *cl = new QVBoxLayout(card);
        cl->setContentsMargins(16, 14, 16, 14);
        cl->setSpacing(6);
        QHBoxLayout *topRow = new QHBoxLayout;
        QLabel *ico = new QLabel(icon);
        ico->setFixedSize(36, 36);
        ico->setAlignment(Qt::AlignCenter);
        ico->setStyleSheet(QString(
            "background: %1; color: %2; border-radius: 10px; font-size: 17px; border: none;")
                               .arg(iconBg, iconFg));
        topRow->addWidget(ico);
        topRow->addStretch();
        QLabel *t = new QLabel(titleText);
        t->setObjectName("CustomerActionTitle");
        t->setStyleSheet("font-size: 15px; font-weight: 700; color: #F4F8FB; border: none; background: transparent;");
        QLabel *d = new QLabel(desc);
        d->setObjectName("CustomerActionDesc");
        d->setWordWrap(true);
        d->setStyleSheet("font-size: 12px; color: #F4F8FB; border: none; background: transparent;");
        QPushButton *btn = new QPushButton("Mở");
        btn->setCursor(Qt::PointingHandCursor);
        btn->setMinimumHeight(34);
        btn->setStyleSheet(
            "QPushButton { background: #12324A; color: #F4F8FB; border: 1px solid #31536B;"
            " border-radius: 8px; font-weight: 600; padding: 6px 14px; }"
            "QPushButton:hover { background: #D6B36A; color: #061522; }");
        cl->addLayout(topRow);
        cl->addWidget(t);
        cl->addWidget(d);
        cl->addStretch();
        cl->addWidget(btn);
        if (btnOut) *btnOut = btn;
        return card;
    };

    // Section 1: Khám phá & Đặt phòng
    layout->addWidget(makeSectionTitle("Khám phá & Đặt phòng"));
    QGridLayout *g1 = new QGridLayout;
    g1->setSpacing(14);
    QPushButton *btnHotels = nullptr, *btnRooms = nullptr, *btnBook = nullptr, *btnQueue = nullptr;
    g1->addWidget(makeActionCard("🏨", "#EAFBFF", "#67E8F9", "Xem khách sạn", "Duyệt hình ảnh và thông tin toàn bộ khách sạn", &btnHotels), 0, 0);
    g1->addWidget(makeActionCard("🛏", "#E0F2FE", "#0284C7", "Xem phòng", "Xem loại phòng, giá/đêm và tình trạng trống", &btnRooms), 0, 1);
    g1->addWidget(makeActionCard("📅", "#DCFCE7", "#16A34A", "Đặt phòng", "Chọn NHIỀU phòng cùng lúc ngay trên màn hình", &btnBook), 0, 2);
    g1->addWidget(makeActionCard("⏳", "#FEF3C7", "#D97706", "Vào hàng đợi", "Đăng ký chờ ưu tiên khi khách sạn đông", &btnQueue), 0, 3);
    layout->addLayout(g1);

    // Section 2: Lưu trú & Dịch vụ
    layout->addWidget(makeSectionTitle("Lưu trú & Dịch vụ"));
    QGridLayout *g2 = new QGridLayout;
    g2->setSpacing(14);
    QPushButton *btnReqService = nullptr, *btnCancelService = nullptr,
                *btnCancelBooking = nullptr, *btnHistory = nullptr, *btnReview = nullptr;
    g2->addWidget(makeActionCard("🍽", "#FEF3C7", "#B45309", "Đặt dịch vụ & Đồ dùng", "Menu đồ ăn/nước uống (+/-) và chọn nhiều dịch vụ", &btnReqService), 0, 0);
    g2->addWidget(makeActionCard("🧾", "#EDE9FE", "#7C3AED", "Yêu cầu dịch vụ của tôi", "Xem và hủy nhiều yêu cầu đang chờ/đã duyệt", &btnCancelService), 0, 1);
    g2->addWidget(makeActionCard("✖", "#FEE2E2", "#DC2626", "Hủy booking", "Chọn và hủy một hoặc nhiều booking chưa check-in", &btnCancelBooking), 0, 2);
    g2->addWidget(makeActionCard("📖", "#E0F2FE", "#0369A1", "Lịch sử đặt phòng", "Theo dõi các đơn đã đặt, check-in, check-out", &btnHistory), 1, 0);
    g2->addWidget(makeActionCard("★", "#FCE7F3", "#BE185D", "Đánh giá phòng", "Chấm sao và gửi nhận xét cho các phòng đã ở", &btnReview), 1, 1);
    QPushButton *btnRestaurant = nullptr;
    g2->addWidget(makeActionCard("🍜", "#FFF7ED", "#C2410C",
                                 "Hôm nay ăn gì?",
                                 "Tìm món, xem quán theo rating và mở Google Maps",
                                 &btnRestaurant), 1, 2);
    layout->addLayout(g2);

    // Section 3: Hỗ trợ & Tài khoản
    layout->addWidget(makeSectionTitle("Hỗ trợ & Tài khoản"));
    QGridLayout *g3 = new QGridLayout;
    g3->setSpacing(14);
    QPushButton *btnAccount = nullptr;
    g3->addWidget(makeActionCard("💬", "#DCFCE7", "#15803D", "Chăm sóc khách hàng", "Gọi điện hoặc nhắn tin trực tiếp với lễ tân", &customerCareButton), 0, 0);
    g3->addWidget(makeActionCard("⚙", "#061522", "#334155", "Cập nhật tài khoản", "Thay đổi họ tên và số điện thoại cá nhân", &btnAccount), 0, 1);
    layout->addLayout(g3);
    layout->addStretch();

    btnBook->setText("Đặt phòng ngay");
    btnBook->setStyleSheet("QPushButton { background: #67E8F9; color: #F4F8FB; border: none; border-radius: 8px; font-weight: 700; padding: 6px 14px; } QPushButton:hover { background: #134E68; }");
    btnReqService->setText("Mở menu dịch vụ");
    btnReqService->setStyleSheet("QPushButton { background: #D97706; color: #F4F8FB; border: none; border-radius: 8px; font-weight: 700; padding: 6px 14px; } QPushButton:hover { background: #B45309; }");

    connect(btnHotels, &QPushButton::clicked, this, [this] { showHotelsGallery(this); });
    connect(btnRooms, &QPushButton::clicked, this, [this] { chooseHotelForRooms(this); });
    connect(btnBook, &QPushButton::clicked, this, &MainWindow::customerBookRoom);
    connect(btnCancelBooking, &QPushButton::clicked, this, &MainWindow::customerCancelBooking);
    connect(btnHistory, &QPushButton::clicked, this, &MainWindow::customerShowHistory);
    connect(btnReview, &QPushButton::clicked, this, &MainWindow::customerAddReview);
    connect(btnRestaurant, &QPushButton::clicked,
            this, &MainWindow::customerRestaurantGuide);
    connect(btnReqService, &QPushButton::clicked, this, &MainWindow::customerRequestService);
    connect(btnCancelService, &QPushButton::clicked, this, &MainWindow::customerCancelService);
    connect(customerCareButton, &QPushButton::clicked, this, &MainWindow::customerCare);
    connect(btnAccount, &QPushButton::clicked, this, &MainWindow::updateOwnAccount);
    connect(btnQueue, &QPushButton::clicked, this, &MainWindow::customerJoinQueue);

    scroll->setWidget(content);
    outer->addWidget(scroll);
    return page;
}

QWidget *MainWindow::createEmployeePortalPage()
{
    QWidget *page = new QWidget;
    QVBoxLayout *layout = new QVBoxLayout(page);
    layout->setContentsMargins(24, 20, 24, 20);
    layout->setSpacing(14);

    // Header bar
    QHBoxLayout *header = new QHBoxLayout;
    QVBoxLayout *titleCol = new QVBoxLayout;
    titleCol->setSpacing(2);
    QLabel *employeeTitle = new QLabel("Khu vực nhân viên");
    employeeTitle->setStyleSheet("font-size: 22px; font-weight: 800; color: #F4F8FB;");
    employeeSessionLabel = new QLabel("Chưa đăng nhập");
    employeeSessionLabel->setStyleSheet("color: #F4F8FB; font-size: 13px;");
    titleCol->addWidget(employeeTitle);
    titleCol->addWidget(employeeSessionLabel);
    header->addLayout(titleCol);
    header->addStretch();

    employeeRegisterButton = new QPushButton("+ Tạo tài khoản NV");
    employeeRegisterButton->setCursor(Qt::PointingHandCursor);
    employeeRegisterButton->setMinimumHeight(40);
    employeeRegisterButton->setObjectName("SecondaryBtn");

    QPushButton *manageEmployeesButton = new QPushButton("Quản lý tài khoản NV");
    manageEmployeesButton->setCursor(Qt::PointingHandCursor);
    manageEmployeesButton->setMinimumHeight(40);
    manageEmployeesButton->setObjectName("SecondaryBtn");

    employeeInboxButton = new QPushButton("💬  Hộp thư CSKH");
    employeeInboxButton->setCursor(Qt::PointingHandCursor);
    employeeInboxButton->setMinimumHeight(40);

    QPushButton *employeeAccount = new QPushButton("⚙  Tài khoản");
    employeeAccount->setObjectName("SecondaryBtn");
    employeeAccount->setCursor(Qt::PointingHandCursor);
    employeeAccount->setMinimumHeight(40);

    header->addWidget(employeeRegisterButton);
    header->addWidget(manageEmployeesButton);
    header->addWidget(employeeInboxButton);
    header->addWidget(employeeAccount);
    layout->addLayout(header);

    // Prominent unread alert banner (shown automatically when unread > 0)
    employeeUnreadBanner = new QFrame;
    employeeUnreadBanner->setVisible(false);
    employeeUnreadBanner->setStyleSheet(
        "QFrame { background: #FEF2F2; border: 2px solid #DC2626; border-radius: 12px; }");
    QHBoxLayout *ebLayout = new QHBoxLayout(employeeUnreadBanner);
    ebLayout->setContentsMargins(16, 11, 16, 11);
    employeeUnreadBannerLabel = new QLabel("🔔  Bạn có tin nhắn mới từ khách hàng!");
    employeeUnreadBannerLabel->setStyleSheet(
        "color: #991B1B; font-size: 14px; font-weight: 700; border: none; background: transparent;");
    QPushButton *openInboxNow = new QPushButton("Mở hộp thư ngay →");
    openInboxNow->setCursor(Qt::PointingHandCursor);
    openInboxNow->setStyleSheet(
        "QPushButton { background: #DC2626; color: #F4F8FB; border-radius: 8px;"
        " padding: 8px 16px; font-weight: 700; }"
        "QPushButton:hover { background: #B91C1C; }");
    connect(openInboxNow, &QPushButton::clicked, this, &MainWindow::employeeChatInbox);
    ebLayout->addWidget(employeeUnreadBannerLabel);
    ebLayout->addStretch();
    ebLayout->addWidget(openInboxNow);
    layout->addWidget(employeeUnreadBanner);

    // Quick KPI row
    QGridLayout *kpiRow = new QGridLayout;
    kpiRow->setHorizontalSpacing(12);
    auto makeEmpCard = [](const QString &lbl, QLabel **out, const QString &accent) -> QFrame * {
        QFrame *f = new QFrame;
        f->setStyleSheet(QString(
            "QFrame { background: #0D2235; border: 1px solid #31536B;"
            " border-left: 4px solid %1; border-radius: 11px; }").arg(accent));
        QVBoxLayout *vl = new QVBoxLayout(f);
        vl->setContentsMargins(14, 10, 14, 10);
        vl->setSpacing(2);
        QLabel *t = new QLabel(lbl);
        t->setStyleSheet("color: #F4F8FB; font-size: 11px; font-weight: 700; border: none; background: transparent;");
        QLabel *v = new QLabel("0");
        v->setStyleSheet("color: #F4F8FB; font-size: 20px; font-weight: 800; border: none; background: transparent;");
        vl->addWidget(t);
        vl->addWidget(v);
        *out = v;
        return f;
    };
    kpiRow->addWidget(makeEmpCard("CHỜ CHECK-IN", &empPendingCheckInValue, "#F59E0B"), 0, 0);
    kpiRow->addWidget(makeEmpCard("ĐANG LƯU TRÚ", &empCheckedInValue, "#0284C7"), 0, 1);
    kpiRow->addWidget(makeEmpCard("DỊCH VỤ CHỜ DUYỆT", &empPendingServiceValue, "#7C3AED"), 0, 2);
    kpiRow->addWidget(makeEmpCard("TIN NHẮN CHƯA ĐỌC", &empUnreadMsgValue, "#DC2626"), 0, 3);
    layout->addLayout(kpiRow);

    // Tabbed workspace
    employeeTabs = new QTabWidget;

    // Tab 1: Bookings
    QWidget *bookingTab = new QWidget;
    bookingTab->setStyleSheet("background: #0D2235;");
    QVBoxLayout *btLayout = new QVBoxLayout(bookingTab);
    btLayout->setContentsMargins(16, 14, 16, 14);
    btLayout->setSpacing(12);
    QHBoxLayout *bActions = new QHBoxLayout;
    QPushButton *employeeCheckIn = new QPushButton("✓  Check-in");
    QPushButton *employeeCheckOut = new QPushButton("⎋  Check-out");
    QPushButton *employeeInvoice = new QPushButton("🧾  Xuất hóa đơn");
    QPushButton *employeeQueue = new QPushButton("⏳  Phục vụ hàng đợi");
    employeeCheckIn->setObjectName("SuccessBtn");
    employeeInvoice->setObjectName("SecondaryBtn");
    employeeQueue->setObjectName("SecondaryBtn");
    for (QPushButton *b : {employeeCheckIn, employeeCheckOut, employeeInvoice, employeeQueue}) {
        b->setMinimumHeight(38);
        b->setCursor(Qt::PointingHandCursor);
        bActions->addWidget(b);
    }
    bActions->addStretch();
    btLayout->addLayout(bActions);

    employeeBookingTable = new QTableWidget;
    employeeBookingTable->setColumnCount(10);
    employeeBookingTable->setHorizontalHeaderLabels(
        {"ID", "Tài khoản", "Mã KS", "Số phòng", "Loại phòng",
         "Số đêm", "Tổng tiền", "Ngày nhận", "Thời gian đặt", "Trạng thái"});
    employeeBookingTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    employeeBookingTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    employeeBookingTable->setAlternatingRowColors(true);
    employeeBookingTable->verticalHeader()->setVisible(false);
    employeeBookingTable->horizontalHeader()->setStretchLastSection(true);
    employeeBookingTable->horizontalHeader()->setMinimumHeight(42);
    employeeBookingTable->verticalHeader()->setDefaultSectionSize(42);
    btLayout->addWidget(employeeBookingTable, 1);
    employeeTabs->addTab(bookingTab, "Quản lý đặt phòng");

    // Tab 2: Service requests
    QWidget *serviceTab = new QWidget;
    serviceTab->setStyleSheet("background: #0D2235;");
    QVBoxLayout *stLayout = new QVBoxLayout(serviceTab);
    stLayout->setContentsMargins(16, 14, 16, 14);
    stLayout->setSpacing(12);
    QHBoxLayout *sActions = new QHBoxLayout;
    QPushButton *approveService = new QPushButton("✓  Duyệt yêu cầu");
    QPushButton *rejectService = new QPushButton("✖  Từ chối");
    QPushButton *completeService = new QPushButton("★  Xác nhận hoàn thành");
    approveService->setObjectName("SuccessBtn");
    rejectService->setObjectName("DangerBtn");
    for (QPushButton *b : {approveService, rejectService, completeService}) {
        b->setMinimumHeight(38);
        b->setCursor(Qt::PointingHandCursor);
        sActions->addWidget(b);
    }
    sActions->addStretch();
    QLabel *multiHint = new QLabel("Mẹo: giữ Ctrl để chọn nhiều dòng, hoặc bấm nút để mở danh sách chọn nhiều.");
    multiHint->setStyleSheet("color: #F4F8FB; font-size: 12px;");
    sActions->addWidget(multiHint);
    stLayout->addLayout(sActions);

    employeeServiceTable = new QTableWidget;
    employeeServiceTable->setColumnCount(11);
    employeeServiceTable->setHorizontalHeaderLabels(
        {"Mã YC", "Booking", "Khách hàng", "Mã KS", "Dịch vụ",
         "Số lượng", "Đơn vị", "Tổng tiền", "Ghi chú", "Trạng thái",
         "Thời gian đặt"});
    employeeServiceTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    employeeServiceTable->setSelectionMode(QAbstractItemView::ExtendedSelection);
    employeeServiceTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    employeeServiceTable->setAlternatingRowColors(true);
    employeeServiceTable->verticalHeader()->setVisible(false);
    employeeServiceTable->horizontalHeader()->setStretchLastSection(true);
    employeeServiceTable->horizontalHeader()->setMinimumHeight(42);
    employeeServiceTable->verticalHeader()->setDefaultSectionSize(42);
    stLayout->addWidget(employeeServiceTable, 1);
    employeeTabs->addTab(serviceTab, "Yêu cầu dịch vụ");

    layout->addWidget(employeeTabs, 1);

    connect(employeeRegisterButton, &QPushButton::clicked, this, &MainWindow::registerEmployee);
    connect(manageEmployeesButton, &QPushButton::clicked, this, &MainWindow::manageEmployees);
    connect(employeeCheckIn, &QPushButton::clicked, this, &MainWindow::checkInBooking);
    connect(employeeCheckOut, &QPushButton::clicked, this, &MainWindow::checkOutBooking);
    connect(employeeInvoice, &QPushButton::clicked, this, &MainWindow::exportInvoice);
    connect(employeeQueue, &QPushButton::clicked, this, &MainWindow::serveNextCustomer);
    connect(approveService, &QPushButton::clicked, this, &MainWindow::approveServiceRequest);
    connect(rejectService, &QPushButton::clicked, this, &MainWindow::rejectServiceRequest);
    connect(completeService, &QPushButton::clicked, this, &MainWindow::completeServiceRequest);
    connect(employeeInboxButton, &QPushButton::clicked, this, &MainWindow::employeeChatInbox);
    connect(employeeAccount, &QPushButton::clicked, this, &MainWindow::updateOwnAccount);
    return page;
}

QWidget *MainWindow::createTablePage(const QString &title,
                                     const QStringList &headers,
                                     QTableWidget **table,
                                     bool hasAddButton)
{
    QWidget *page = new QWidget;
    QVBoxLayout *layout = new QVBoxLayout(page);
    layout->setContentsMargins(28, 22, 28, 22);
    layout->setSpacing(14);

    QHBoxLayout *top = new QHBoxLayout;
    QVBoxLayout *titleCol = new QVBoxLayout;
    titleCol->setSpacing(2);
    QLabel *titleLabel = new QLabel(title);
    titleLabel->setStyleSheet("font-size: 22px; font-weight: 800; color: #F4F8FB;");
    QLabel *sub = new QLabel("Quản lý dữ liệu " + title.toLower() + " trong hệ thống");
    sub->setStyleSheet("color: #F4F8FB; font-size: 13px;");
    titleCol->addWidget(titleLabel);
    titleCol->addWidget(sub);
    top->addLayout(titleCol);
    top->addStretch();

    if (hasAddButton) {
        QPushButton *add = new QPushButton("+ Thêm mới");
        add->setCursor(Qt::PointingHandCursor);
        add->setMinimumHeight(38);
        if (title == "Khách sạn")
            connect(add, &QPushButton::clicked, this, &MainWindow::addHotel);
        else if (title == "Phòng")
            connect(add, &QPushButton::clicked, this, &MainWindow::addRoom);
        else if (title == "Khách hàng")
            connect(add, &QPushButton::clicked, this, &MainWindow::addCustomer);
        else if (title == "Đặt phòng")
            connect(add, &QPushButton::clicked, this, &MainWindow::addBooking);
        else if (title == "Dịch vụ")
            connect(add, &QPushButton::clicked, this, &MainWindow::addService);
        top->addWidget(add);
    }
    auto addAction = [this, &top](const QString &text, void (MainWindow::*handler)(),
                                  const QString &objectName = "SecondaryBtn") {
        QPushButton *button = new QPushButton(text);
        button->setObjectName(objectName);
        button->setCursor(Qt::PointingHandCursor);
        button->setMinimumHeight(38);
        connect(button, &QPushButton::clicked, this, handler);
        top->addWidget(button);
    };
    if (title == "Khách sạn") {
        addAction("Sửa", &MainWindow::editHotel);
        addAction("Xóa", &MainWindow::deleteHotel, "DangerBtn");
    } else if (title == "Phòng") {
        addAction("Sửa", &MainWindow::editRoom);
        addAction("Xóa", &MainWindow::deleteRoom, "DangerBtn");
    } else if (title == "Khách hàng") {
        addAction("Sửa", &MainWindow::editCustomer);
        addAction("Xóa", &MainWindow::deleteCustomer, "DangerBtn");
    } else if (title == "Đặt phòng") {
        addAction("Sửa", &MainWindow::editBooking);
        addAction("Hủy", &MainWindow::cancelBooking, "DangerBtn");
        addAction("Xóa", &MainWindow::deleteBooking, "DangerBtn");
    } else if (title == "Dịch vụ") {
        addAction("Sửa", &MainWindow::editService);
        addAction("Xóa", &MainWindow::deleteService, "DangerBtn");
        addAction("Duyệt yêu cầu", &MainWindow::approveServiceRequest, "SuccessBtn");
        addAction("Từ chối yêu cầu", &MainWindow::rejectServiceRequest, "DangerBtn");
        addAction("Quản lý đồ dùng & ảnh", &MainWindow::manageAmenityMenu);
    }
    layout->addLayout(top);

    QFrame *tableCard = new QFrame;
    tableCard->setStyleSheet("QFrame { background: #0D2235; border: 1px solid #31536B; border-radius: 14px; }");
    QVBoxLayout *tcLayout = new QVBoxLayout(tableCard);
    tcLayout->setContentsMargins(2, 2, 2, 2);

    *table = new QTableWidget;
    (*table)->setColumnCount(headers.size());
    (*table)->setHorizontalHeaderLabels(headers);
    (*table)->setSelectionBehavior(QAbstractItemView::SelectRows);
    (*table)->setEditTriggers(QAbstractItemView::NoEditTriggers);
    (*table)->setAlternatingRowColors(true);
    (*table)->verticalHeader()->setVisible(false);
    (*table)->horizontalHeader()->setStretchLastSection(true);
    (*table)->horizontalHeader()->setMinimumHeight(42);
    (*table)->verticalHeader()->setDefaultSectionSize(44);
    tcLayout->addWidget(*table);
    layout->addWidget(tableCard, 1);
    return page;
}

static QString dataFilePath(const QString &name)
{
    const QString appDir = QApplication::applicationDirPath();
    const QString currentDir = QDir::currentPath();
    const QString projectDir = QFileInfo(appDir).dir().absolutePath();

    const QStringList candidates = {
        appDir + "/data/" + name,
        appDir + "/" + name,
        projectDir + "/data/" + name,
        projectDir + "/" + name,
        currentDir + "/data/" + name,
        currentDir + "/" + name
    };
    for (const QString &candidate : candidates)
        if (QFile::exists(candidate))
            return candidate;

    return currentDir + "/data/" + name;
}

static QList<QStringList> readPipeFile(const QString &name)
{
    QList<QStringList> rows;
    QFile file(dataFilePath(name));
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return rows;
    QTextStream stream(&file);
    while (!stream.atEnd()) {
        const QString line = stream.readLine().trimmed();
        if (!line.isEmpty())
            rows.append(line.split('|'));
    }
    return rows;
}

static QString formatMoney(const QString &value)
{
    bool ok = false;
    const double amount = value.toDouble(&ok);
    if (!ok)
        return value;
    const QLocale vietnamese(QLocale::Vietnamese, QLocale::Vietnam);
    return vietnamese.toString(qRound64(amount));
}

static void normalizeBooking(QStringList &row)
{
    if (row.size() < 8)
        return;
    if (row.size() < 9)
        row.append(QString::number(QDateTime::currentSecsSinceEpoch()));
    if (row.size() < 10)
        row.append("0");
    if (row.size() < 11)
        row.append("");
    if (row.size() < 12)
        row.append("");
    if (row.size() < 13)
        row.append("0");
    if (row.size() < 14)
        row.append("0");
    if (row.size() < 15)
        row.append("");
    if (row.size() < 16)
        row.append("");
}

static int findRoomRow(const QList<QStringList> &rooms,
                       const QString &hotelId, const QString &roomNumber)
{
    for (int i = 0; i < rooms.size(); ++i)
        if (rooms[i].size() >= 5 && rooms[i][0] == roomNumber && rooms[i][1] == hotelId)
            return i;
    return -1;
}

void MainWindow::saveLines(const QString &fileName,
                           const QList<QStringList> &rows)
{
    QFile file(dataFilePath(fileName));
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
        QMessageBox::warning(this, "Lỗi", "Không thể lưu " + fileName);
        return;
    }
    QTextStream stream(&file);
    for (const QStringList &row : rows)
        stream << row.join('|') << '\n';
}

void MainWindow::loadHotels()
{
    const QList<QStringList> rows = readPipeFile("hotels.txt");
    hotelTable->setRowCount(rows.size());
    for (int r = 0; r < rows.size(); ++r) {
        for (int c = 0; c < rows[r].size() && c < hotelTable->columnCount(); ++c) {
            QString value = rows[r][c];
            if (c == 3)
                value = value.isEmpty() ? "Chưa có" : "Có ảnh";
            hotelTable->setItem(r, c, new QTableWidgetItem(value));
        }
    }
    hotelCardValue->setText(QString::number(rows.size()));
}

void MainWindow::loadRooms()
{
    const QList<QStringList> rows = readPipeFile("rooms.txt");
    roomTable->setRowCount(rows.size());
    for (int r = 0; r < rows.size(); ++r) {
        QStringList displayed;
        for (int c = 0; c < 6 && c < rows[r].size(); ++c)
            displayed.append(rows[r][c]);
        if (displayed.size() >= 4)
            displayed[3] = formatMoney(displayed[3]);
        if (displayed.size() >= 5)
            displayed[4] = (displayed[4] == "1") ? "Trống" : "Đã đặt";
        if (displayed.size() >= 6)
            displayed[5] = displayed[5].isEmpty() ? "Chưa có" : "Có ảnh";
        for (int c = 0; c < displayed.size(); ++c)
            roomTable->setItem(r, c, new QTableWidgetItem(displayed[c]));
    }
    roomCardValue->setText(QString::number(rows.size()));
}

void MainWindow::loadCustomers()
{
    const QList<QStringList> rows = readPipeFile("customers.txt");
    customerTable->setRowCount(rows.size());
    for (int r = 0; r < rows.size(); ++r) {
        if (rows[r].size() >= 4) {
            customerTable->setItem(r, 0, new QTableWidgetItem(rows[r][0]));
            customerTable->setItem(r, 1, new QTableWidgetItem(rows[r][2]));
            customerTable->setItem(r, 2, new QTableWidgetItem(rows[r][3]));
        }
    }
    customerCardValue->setText(QString::number(rows.size()));
}

void MainWindow::loadBookings()
{
    const QList<QStringList> rows = readPipeFile("bookings.txt");
    const QList<QStringList> rooms = readPipeFile("rooms.txt");
    bookingTable->setRowCount(rows.size());
    employeeBookingTable->setRowCount(rows.size());
    int checkedInCount = 0;
    int checkedOutCount = 0;
    for (int r = 0; r < rows.size(); ++r) {
        QStringList row = rows[r];
        const int originalFieldCount = row.size();
        if (row.size() >= 8) normalizeBooking(row);
        if (row.size() < 14)
            continue;
        if (row[7] == "1" && row[12] != "1")
            ++checkedInCount;
        if (row[12] == "1")
            ++checkedOutCount;
        const QString status = row[12] == "1" ? "Đã check-out"
            : row[6] == "0" ? "Đã hủy"
            : row[7] == "1" ? "Đã check-in"
            : row[3] == "0" ? "Chưa có phòng" : "Chờ check-in";
        const QString displayedRoom = row[3] == "0" ? "Chưa có phòng" : row[3];
        QString checkinTime = "Chưa check-in";
        if (row[7] == "1") {
            bool timestampOk = false;
            const qint64 timestamp = row[9].toLongLong(&timestampOk);
            const QDateTime checkedInAt = timestampOk && timestamp > 0
                ? QDateTime::fromSecsSinceEpoch(timestamp) : QDateTime();
            checkinTime = checkedInAt.isValid()
                ? checkedInAt.toString("dd/MM/yyyy HH:mm:ss")
                : "Không có dữ liệu";
        }
        QString checkoutTime = "Chưa check-out";
        if (row[12] == "1") {
            bool timestampOk = false;
            const qint64 timestamp = row[13].toLongLong(&timestampOk);
            const QDateTime checkedOutAt = timestampOk && timestamp > 0
                ? QDateTime::fromSecsSinceEpoch(timestamp) : QDateTime();
            checkoutTime = checkedOutAt.isValid()
                ? checkedOutAt.toString("dd/MM/yyyy HH:mm:ss")
                : "Không có dữ liệu";
        }
        const QString arrivalTime = row[14].isEmpty() ? "Chưa chọn" : row[14];
        bool bookingTimeOk = false;
        const qint64 bookingTimestamp = originalFieldCount >= 9
            ? row[8].toLongLong(&bookingTimeOk) : 0;
        const QString bookingTime = bookingTimeOk && bookingTimestamp > 0
            ? QDateTime::fromSecsSinceEpoch(bookingTimestamp)
                  .toString("dd/MM/yyyy HH:mm:ss")
            : "Không có dữ liệu";
        const QString plannedArrival = row[10] +
            (row[14].isEmpty() ? QString() : " " + row[14]);
        const QStringList displayed = {row[0], row[1], row[2], displayedRoom,
                                       row[4], formatMoney(row[5]), row[10], arrivalTime,
                                       status, checkinTime, checkoutTime};
        QString roomType = row[11];
        if (roomType.isEmpty() && row[3] != "0")
            for (const QStringList &room : rooms)
                if (room.size() >= 3 && room[0] == row[3] && room[1] == row[2]) {
                    roomType = room[2];
                    break;
                }
        const QStringList employeeDisplayed = {row[0], row[1], row[2], displayedRoom,
                                               roomType, row[4], formatMoney(row[5]),
                                               plannedArrival, bookingTime, status};
        for (int c = 0; c < displayed.size(); ++c)
            bookingTable->setItem(r, c, new QTableWidgetItem(displayed[c]));
        for (int c = 0; c < employeeDisplayed.size(); ++c)
            employeeBookingTable->setItem(r, c, new QTableWidgetItem(employeeDisplayed[c]));
        const QColor statusColor = lightTheme
            ? (row[12] == "1" ? QColor("#166534")
               : row[6] == "0" ? QColor("#B91C1C")
               : row[7] == "1" ? QColor("#1E40AF")
               : row[3] == "0" ? QColor("#92400E")
                               : QColor("#475569"))
            : (row[12] == "1" ? QColor("#218838")
               : row[6] == "0" ? QColor("#B42318")
               : row[7] == "1" ? QColor("#1769AA")
               : row[3] == "0" ? QColor("#A15C00")
                               : QColor("#596579"));
        bookingTable->item(r, 8)->setForeground(statusColor);
        employeeBookingTable->item(r, 9)->setForeground(statusColor);
    }
    bookingCardValue->setText(QString::number(rows.size()));
    checkedInCardValue->setText(QString::number(checkedInCount));
    checkedOutCardValue->setText(QString::number(checkedOutCount));
}

void MainWindow::loadReviews()
{
    const QList<QStringList> rows = readPipeFile("reviews.txt");
    reviewTable->setRowCount(rows.size());
    for (int r = 0; r < rows.size(); ++r) {
        for (int c = 0; c < 5 && c < rows[r].size(); ++c)
            reviewTable->setItem(r, c, new QTableWidgetItem(rows[r][c]));
    }
}

void MainWindow::updateRevenueChart()
{
    QList<double> roomValues;
    QList<double> serviceValues;
    QStringList labels;
    double roomRevenueTotal = 0;
    double paidServiceTotal = 0;
    const QDate firstMonth = QDate::currentDate().addMonths(-5);
    for (int i = 0; i < 6; ++i) {
        const QDate month = firstMonth.addMonths(i);
        roomValues.append(0);
        serviceValues.append(0);
        labels.append(month.toString("MMM yy"));
    }
    const QList<QStringList> bookings = readPipeFile("bookings.txt");
    QList<QStringList> normalizedBookings;
    for (QStringList row : bookings) {
        normalizeBooking(row);
        normalizedBookings.append(row);
    }
    for (const QStringList &row : normalizedBookings) {
        if (row.size() < 14 || row.value(12) != "1")
            continue;
        const double amount = row.value(5).toDouble();
        roomRevenueTotal += amount;
        bool timestampOk = false;
        const qint64 timestamp = row[13].toLongLong(&timestampOk);
        if (!timestampOk || timestamp <= 0)
            continue;
        const QDate checkoutMonth = QDateTime::fromSecsSinceEpoch(timestamp).date();
        const int index = (checkoutMonth.year() - firstMonth.year()) * 12
                          + checkoutMonth.month() - firstMonth.month();
        if (index >= 0 && index < roomValues.size())
            roomValues[index] += amount;
    }
    for (const QStringList &request : readPipeFile("rentals.txt")) {
        if (request.size() < 9 || request[8] != "4")
            continue;
        const double amount = request.value(7).toDouble();
        paidServiceTotal += amount;

        for (const QStringList &booking : normalizedBookings) {
            if (booking.size() < 10 || booking[0] != request[1])
                continue;
            bool timestampOk = false;
            const qint64 timestamp = booking[13].toLongLong(&timestampOk);
            QDate revenueMonth;
            if (timestampOk && timestamp > 0)
                revenueMonth = QDateTime::fromSecsSinceEpoch(timestamp).date();
            else {
                const qint64 checkinTimestamp = booking[9].toLongLong(&timestampOk);
                revenueMonth = timestampOk && checkinTimestamp > 0
                    ? QDateTime::fromSecsSinceEpoch(checkinTimestamp).date()
                    : QDate::currentDate();
            }
            const int index = (revenueMonth.year() - firstMonth.year()) * 12
                              + revenueMonth.month() - firstMonth.month();
            if (index >= 0 && index < serviceValues.size())
                serviceValues[index] += amount;
            break;
        }
    }
    static_cast<RevenueChartWidget *>(revenueChart)->setMonthlyRevenue(
        roomValues, serviceValues, labels,
        roomRevenueTotal + paidServiceTotal,
        roomRevenueTotal,
        paidServiceTotal);
    if (totalRevenueCardValue)
        totalRevenueCardValue->setText(formatMoney(QString::number(roomRevenueTotal + paidServiceTotal, 'f', 0)) + " VND");
    if (checkoutReceivableCardValue)
        checkoutReceivableCardValue->setText(formatMoney(QString::number(roomRevenueTotal, 'f', 0)) + " VND");
    if (paidServiceCardValue)
        paidServiceCardValue->setText(formatMoney(QString::number(paidServiceTotal, 'f', 0)) + " VND");
}

int MainWindow::countUnreadForEmployee(const QString &employeeUsername) const
{
    if (employeeUsername.isEmpty())
        return 0;
    int unread = 0;
    QFile file(dataFilePath("support_chats.txt"));
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream stream(&file);
        while (!stream.atEnd()) {
            const QStringList fields = stream.readLine().split('\t');
            if (fields.size() < 5 || fields[1] != employeeUsername ||
                fields[2] == employeeUsername)
                continue;
            if (fields.size() < 6 || fields[5] != "1")
                ++unread;
        }
    }
    return unread;
}

int MainWindow::countUnreadForCustomer(const QString &customerUsername) const
{
    if (customerUsername.isEmpty())
        return 0;
    int unread = 0;
    QFile file(dataFilePath("support_chats.txt"));
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream stream(&file);
        while (!stream.atEnd()) {
            const QStringList fields = stream.readLine().split('\t');
            if (fields.size() < 5 || fields[0] != customerUsername ||
                fields[2] == customerUsername)
                continue;
            if (fields.size() < 6 || fields[5] != "1")
                ++unread;
        }
    }
    return unread;
}

void MainWindow::updateSupportUnreadBadge()
{
    const int empUnread = (!currentEmployee.isEmpty() && !currentAdmin)
        ? countUnreadForEmployee(currentEmployee) : 0;
    const int custUnread = !currentCustomer.isEmpty()
        ? countUnreadForCustomer(currentCustomer) : 0;

    // Employee Inbox Button + Prominent Alert Banner + Sidebar Nav Badge
    if (employeeInboxButton) {
        if (empUnread > 0) {
            employeeInboxButton->setText(QString("🔔  Hộp thư CSKH  (%1 MỚI)").arg(empUnread));
            employeeInboxButton->setStyleSheet(lightTheme
                ? "QPushButton { background: #B91C1C; color: #FFFFFF; border: 2px solid #7F1D1D;"
                  " border-radius: 9px; padding: 8px 16px; font-weight: 800; }"
                  "QPushButton:hover { background: #991B1B; }"
                : "QPushButton { background: #DC2626; color: #F4F8FB; border: 2px solid #991B1B;"
                  " border-radius: 9px; padding: 8px 16px; font-weight: 800; }"
                  "QPushButton:hover { background: #B91C1C; }");
        } else {
            employeeInboxButton->setText("💬  Hộp thư CSKH");
            employeeInboxButton->setStyleSheet(lightTheme
                ? "QPushButton { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #C8A55E, stop:1 #A8823B);"
                  " color: #FFFFFF; border: 1px solid #967230; border-radius: 9px; padding: 8px 16px; font-weight: 700; }"
                  "QPushButton:hover { background: #8A6A2F; }"
                : "QPushButton { background: #67E8F9; color: #F4F8FB; border: none;"
                  " border-radius: 9px; padding: 8px 16px; font-weight: 600; }"
                  "QPushButton:hover { background: #134E68; }");
        }
    }
    if (employeeUnreadBanner && employeeUnreadBannerLabel) {
        employeeUnreadBanner->setVisible(empUnread > 0);
        if (empUnread > 0)
            employeeUnreadBannerLabel->setText(
                QString("🔔  THÔNG BÁO: Bạn có %1 tin nhắn mới từ khách hàng đang chờ phản hồi!")
                    .arg(empUnread));
    }
    if (employeeNavButton) {
        if (empUnread > 0) {
            employeeNavButton->setText(QString("  🔔  Khu vực nhân viên  (%1)").arg(empUnread));
            employeeNavButton->setProperty("hasUnread", true);
        } else {
            employeeNavButton->setText("  ♧   Khu vực nhân viên");
            employeeNavButton->setProperty("hasUnread", false);
        }
        employeeNavButton->style()->unpolish(employeeNavButton);
        employeeNavButton->style()->polish(employeeNavButton);
    }
    if (empUnreadMsgValue) {
        empUnreadMsgValue->setText(QString::number(empUnread));
        empUnreadMsgValue->setStyleSheet(empUnread > 0
            ? "color: #DC2626; font-size: 20px; font-weight: 800; border: none; background: transparent;"
            : (lightTheme
                ? "color: #1A2230; font-size: 20px; font-weight: 800; border: none; background: transparent;"
                : "color: #F4F8FB; font-size: 20px; font-weight: 800; border: none; background: transparent;"));
    }

    // Customer Care Button + Prominent Alert Banner + Sidebar Nav Badge
    if (customerCareButton) {
        if (custUnread > 0) {
            customerCareButton->setText(QString("🔔  Xem %1 tin nhắn mới").arg(custUnread));
            customerCareButton->setStyleSheet(
                "QPushButton { background: #DC2626; color: #FFFFFF; border: none;"
                " border-radius: 8px; font-weight: 700; padding: 6px 14px; }"
                "QPushButton:hover { background: #B91C1C; }");
        } else {
            customerCareButton->setText("Mở CSKH");
            customerCareButton->setStyleSheet(lightTheme
                ? "QPushButton { background: #F5EFE4; color: #2D3645; border: 1px solid #DFD4C0;"
                  " border-radius: 8px; font-weight: 600; padding: 6px 14px; }"
                  "QPushButton:hover { background: #B8924A; color: #FFFFFF; border-color: #9F7B38; }"
                : "QPushButton { background: #061522; color: #F4F8FB; border: none;"
                  " border-radius: 8px; font-weight: 600; padding: 6px 14px; }"
                  "QPushButton:hover { background: #67E8F9; color: #F4F8FB; }");
        }
    }
    if (customerUnreadBanner && customerUnreadBannerLabel) {
        customerUnreadBanner->setVisible(custUnread > 0);
        if (custUnread > 0)
            customerUnreadBannerLabel->setText(
                QString("🔔  THÔNG BÁO: Bạn có %1 tin nhắn mới từ lễ tân!")
                    .arg(custUnread));
    }
    if (customerPortalButton) {
        if (custUnread > 0) {
            customerPortalButton->setText(QString("  🔔  Khu vực khách  (%1)").arg(custUnread));
            customerPortalButton->setProperty("hasUnread", true);
        } else {
            customerPortalButton->setText("  ☺   Khu vực khách hàng");
            customerPortalButton->setProperty("hasUnread", false);
        }
        customerPortalButton->style()->unpolish(customerPortalButton);
        customerPortalButton->style()->polish(customerPortalButton);
    }
    if (custUnreadMsgValue)
        custUnreadMsgValue->setText(QString::number(custUnread));
}

void MainWindow::refreshPortalSummaries()
{
    const QList<QStringList> bookings = readPipeFile("bookings.txt");
    const QList<QStringList> requests = readPipeFile("rentals.txt");

    // Employee KPIs
    int pendingCheckIn = 0;
    int activeStays = 0;
    for (QStringList b : bookings) {
        if (b.size() < 8) continue;
        normalizeBooking(b);
        if (b[6] == "1" && b[7] == "0" && b[12] != "1") ++pendingCheckIn;
        if (b[6] == "1" && b[7] == "1" && b[12] != "1") ++activeStays;
    }
    int pendingServices = 0;
    for (const QStringList &r : requests)
        if (r.size() >= 9 && (r[8] == "0" || r[8].isEmpty()))
            ++pendingServices;

    if (empPendingCheckInValue) empPendingCheckInValue->setText(QString::number(pendingCheckIn));
    if (empCheckedInValue) empCheckedInValue->setText(QString::number(activeStays));
    if (empPendingServiceValue) empPendingServiceValue->setText(QString::number(pendingServices));
    if (employeeTabs && employeeTabs->count() >= 2) {
        employeeTabs->setTabText(0, QString("Quản lý đặt phòng  (%1)").arg(bookings.size()));
        employeeTabs->setTabText(1, pendingServices > 0
            ? QString("Yêu cầu dịch vụ  (%1 chờ duyệt)").arg(pendingServices)
            : QString("Yêu cầu dịch vụ  (%1)").arg(requests.size()));
    }

    // Customer KPIs
    if (!currentCustomer.isEmpty()) {
        int custStays = 0;
        for (QStringList b : bookings) {
            if (b.size() < 8 || b[1] != currentCustomer) continue;
            normalizeBooking(b);
            if (b[6] == "1" && b[7] == "1" && b[12] != "1") ++custStays;
        }
        int custServices = 0;
        for (const QStringList &r : requests)
            if (r.size() >= 9 && r[3] == currentCustomer && (r[8] == "0" || r[8] == "1"))
                ++custServices;
        if (custStayCountValue) custStayCountValue->setText(QString::number(custStays));
        if (custServiceCountValue) custServiceCountValue->setText(QString::number(custServices));
    }
}

void MainWindow::refreshAll()
{
    loadHotels();
    loadRooms();
    loadCustomers();
    loadBookings();
    loadReviews();
    loadServices();
    loadServiceRequests();
    updateRevenueChart();
    if (customerSessionLabel) {
        QString fullName = currentCustomer;
        for (const QStringList &c : readPipeFile("customers.txt"))
            if (c.size() >= 3 && c[0] == currentCustomer) { fullName = c[2]; break; }
        customerSessionLabel->setText(currentCustomer.isEmpty()
                                           ? "Chưa đăng nhập"
                                           : QString("Xin chào, %1 (@%2)").arg(fullName, currentCustomer));
    }
    if (employeeSessionLabel) {
        QString empInfo = "Chưa đăng nhập nhân viên";
        if (currentAdmin) {
            empInfo = "Quyền Quản trị viên • Toàn bộ hệ thống khách sạn";
        } else if (!currentEmployee.isEmpty()) {
            QString fullName = currentEmployee;
            QString hotelId;
            for (const QStringList &e : readPipeFile("employees.txt"))
                if (e.size() >= 3 && e[0] == currentEmployee) {
                    fullName = e[2];
                    if (e.size() >= 5) hotelId = e[4];
                    break;
                }
            empInfo = QString("Xin chào, %1 (@%2)%3")
                          .arg(fullName, currentEmployee,
                               hotelId.isEmpty() ? "" : "  •  Phụ trách: " + hotelId);
        }
        employeeSessionLabel->setText(empInfo);
    }
    if (sidebarUserName && sidebarUserRole) {
        if (currentAdmin) {
            sidebarUserName->setText("Quản trị viên");
            sidebarUserRole->setText("ADMIN • @admin");
        } else if (!currentEmployee.isEmpty()) {
            sidebarUserName->setText(currentEmployee);
            sidebarUserRole->setText("NHÂN VIÊN LỄ TÂN");
        } else if (!currentCustomer.isEmpty()) {
            sidebarUserName->setText(currentCustomer);
            sidebarUserRole->setText("KHÁCH HÀNG");
        } else {
            sidebarUserName->setText("Chưa đăng nhập");
            sidebarUserRole->setText("Khách");
        }
    }
    refreshPortalSummaries();
    updateSupportUnreadBadge();
    updateAccessControl();
}

void MainWindow::updateAccessControl()
{
    const bool isEmployee = !currentEmployee.isEmpty() && !currentAdmin;
    const bool isCustomer = !currentCustomer.isEmpty();
    sidebar->setVisible(currentAdmin || isEmployee || isCustomer);
    for (QPushButton *button : adminNavButtons)
        button->setVisible(currentAdmin);
    for (QPushButton *button : employeeNavButtons)
        button->setVisible(currentAdmin || isEmployee);
    customerPortalButton->setVisible(isCustomer);
    refreshButton->setVisible(currentAdmin || isEmployee);
    logoutButton->setVisible(currentAdmin || isEmployee || isCustomer);
    employeeRegisterButton->setVisible(currentAdmin);

    const int page = stack->currentIndex();
    if (currentAdmin && !(page >= 1 && page <= 6) && page != 8 && page != 9)
        stack->setCurrentIndex(1);
    else if (isEmployee && page != 8)
        stack->setCurrentIndex(8);
    else if (isCustomer && page != 7)
        stack->setCurrentIndex(7);
    else if (!currentAdmin && !isEmployee && !isCustomer)
        stack->setCurrentIndex(0);
}

void MainWindow::filterTables(const QString &text)
{
    const QString needle = text.trimmed();
    auto filter = [needle](QTableWidget *table) {
        if (!table)
            return;
        for (int row = 0; row < table->rowCount(); ++row) {
            bool match = needle.isEmpty();
            if (!match) {
                for (int col = 0; col < table->columnCount(); ++col) {
                    QTableWidgetItem *item = table->item(row, col);
                    if (item && item->text().contains(needle, Qt::CaseInsensitive)) {
                        match = true;
                        break;
                    }
                }
            }
            table->setRowHidden(row, !match);
        }
    };
    filter(hotelTable);
    filter(roomTable);
    filter(customerTable);
    filter(bookingTable);
    filter(reviewTable);
    filter(serviceTable);
    filter(employeeBookingTable);
    filter(employeeServiceTable);
}

void MainWindow::showDashboard() { if (currentAdmin) stack->setCurrentIndex(1); }
void MainWindow::showHotels() { if (currentAdmin) stack->setCurrentIndex(2); }
void MainWindow::showRooms() { if (currentAdmin) stack->setCurrentIndex(3); }
void MainWindow::showCustomers() { if (currentAdmin) stack->setCurrentIndex(4); }
void MainWindow::showBookings() { if (currentAdmin) stack->setCurrentIndex(5); }
void MainWindow::showReviews() { if (currentAdmin) stack->setCurrentIndex(6); }
void MainWindow::showServices() { if (currentAdmin) stack->setCurrentIndex(9); }
void MainWindow::showCustomerPortal() { if (!currentCustomer.isEmpty()) stack->setCurrentIndex(7); }
void MainWindow::showEmployeePortal()
{
    if (currentAdmin || !currentEmployee.isEmpty())
        stack->setCurrentIndex(8);
}

int MainWindow::selectedRow(QTableWidget *table)
{
    if (!table || !table->selectionModel() || !table->selectionModel()->hasSelection()) {
        QMessageBox::information(this, "Chọn dữ liệu", "Hãy chọn một dòng trước.");
        return -1;
    }
    return table->selectionModel()->selectedRows().first().row();
}

void MainWindow::loadServices()
{
    const QList<QStringList> rows = readPipeFile("services.txt");
    int activeServices = 0;
    for (const QStringList &row : rows)
        if (row.size() >= 5 && row[4] == "1")
            ++activeServices;
    if (serviceCardValue)
        serviceCardValue->setText(QString::number(activeServices));
    serviceTable->setRowCount(rows.size());
    for (int r = 0; r < rows.size(); ++r) {
        if (rows[r].size() < 5)
            continue;
        const QString status = rows[r][4] == "1" ? "Đang hoạt động" : "Tạm dừng";
        const QStringList displayed = {rows[r][0], rows[r][1], rows[r][2],
                                       formatMoney(rows[r][3]), status};
        for (int c = 0; c < displayed.size(); ++c)
            serviceTable->setItem(r, c,
                                  new QTableWidgetItem(displayed[c]));
    }
}

void MainWindow::loadServiceRequests()
{
    if (!employeeServiceTable)
        return;

    int confirmedRequests = 0;
    for (const QStringList &request : readPipeFile("rentals.txt"))
        if (request.size() >= 9 && (request[8] == "1" || request[8] == "4"))
            ++confirmedRequests;
    if (serviceConfirmedCardValue)
        serviceConfirmedCardValue->setText(QString::number(confirmedRequests));

    QString managedHotelId;
    if (!currentAdmin && !currentEmployee.isEmpty()) {
        for (const QStringList &employee : readPipeFile("employees.txt"))
            if (!employee.isEmpty() && employee[0] == currentEmployee) {
                if (employee.size() >= 5)
                    managedHotelId = employee[4];
                break;
            }
    }

    const QList<QStringList> bookings = readPipeFile("bookings.txt");
    const QList<QStringList> services = readPipeFile("services.txt");
    const QList<QStringList> requests = readPipeFile("rentals.txt");
    QList<QStringList> visibleRequests;
    for (const QStringList &request : requests) {
        if (request.size() < 9)
            continue;
        QString hotelId;
        for (const QStringList &booking : bookings)
            if (booking.size() >= 3 && booking[0] == request[1]) {
                hotelId = booking[2];
                break;
            }
        if (!managedHotelId.isEmpty() && hotelId != managedHotelId)
            continue;
        visibleRequests.append(request);
    }

    employeeServiceTable->setRowCount(visibleRequests.size());
    for (int r = 0; r < visibleRequests.size(); ++r) {
        const QStringList &request = visibleRequests[r];
        QString hotelId;
        for (const QStringList &booking : bookings)
            if (booking.size() >= 3 && booking[0] == request[1]) {
                hotelId = booking[2];
                break;
            }
        QString serviceName = "Dịch vụ #" + request[2];
        for (const QStringList &service : services)
            if (service.size() >= 2 && service[0] == request[2]) {
                serviceName = service[1];
                break;
            }
        const QString approvalStatus = request[8];
        const QString status = approvalStatus == "1" ? "Đã duyệt"
                             : approvalStatus == "2" ? "Đã từ chối"
                             : approvalStatus == "3" ? "Đã hủy"
                             : approvalStatus == "4" ? "Đã hoàn thành"
                                                     : "Chờ duyệt";
        const QString note = request.size() >= 12 ? request[11] : "";
        bool requestTimeOk = false;
        const qint64 requestTimestamp = request.size() >= 13
            ? request[12].toLongLong(&requestTimeOk) : 0;
        const QString requestTime = requestTimeOk && requestTimestamp > 0
            ? QDateTime::fromSecsSinceEpoch(requestTimestamp)
                  .toString("dd/MM/yyyy HH:mm:ss")
            : "Không có dữ liệu";
        const QStringList displayed = {
            request[0], request[1], request[3], hotelId, serviceName,
            request.size() >= 10 ? request[9] : "",
            request.size() >= 11 ? request[10] : "",
            request.size() >= 8 ? formatMoney(request[7]) : "0",
            note, status, requestTime
        };
        for (int c = 0; c < displayed.size(); ++c)
            employeeServiceTable->setItem(r, c, new QTableWidgetItem(displayed[c]));
        const QColor statusColor = lightTheme
            ? (approvalStatus == "4" ? QColor("#166534")
               : approvalStatus == "1" ? QColor("#1E40AF")
               : approvalStatus == "0" || approvalStatus.isEmpty()
                   ? QColor("#92400E")
                   : QColor("#B91C1C"))
            : (approvalStatus == "4" ? QColor("#218838")
               : approvalStatus == "1" ? QColor("#1769AA")
               : approvalStatus == "0" || approvalStatus.isEmpty()
                   ? QColor("#A15C00")
                   : QColor("#B42318"));
        employeeServiceTable->item(r, 9)->setForeground(statusColor);
    }
}

void MainWindow::manageAmenityMenu()
{
    if (!currentAdmin) {
        QMessageBox::information(this, "Quản lý đồ dùng",
                                 "Chức năng này chỉ dành cho quản trị viên.");
        return;
    }

    QList<AmenityMenuItem> items = loadAmenityMenu();
    QDialog dialog(this);
    dialog.setWindowTitle("Quản lý đồ dùng & ảnh mặt hàng");
    dialog.resize(980, 620);
    dialog.setStyleSheet("QDialog { background: #061522; }");
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    layout->setContentsMargins(22, 18, 22, 18);
    layout->setSpacing(12);

    QLabel *title = new QLabel("Danh mục đồ dùng khách sạn");
    title->setStyleSheet("font-size: 20px; font-weight: 800; color: #F4F8FB;");
    QLabel *subtitle = new QLabel(
        "Thêm loại đồ dùng, nhập giá và chọn ảnh để khách hàng dễ nhận diện.");
    subtitle->setStyleSheet("color: #F4F8FB;");
    layout->addWidget(title);
    layout->addWidget(subtitle);

    QTableWidget *table = new QTableWidget;
    table->setColumnCount(6);
    table->setHorizontalHeaderLabels(
        {"Tên mặt hàng", "Đơn vị", "Danh mục", "Giá", "Ảnh", "Trạng thái"});
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setAlternatingRowColors(true);
    table->horizontalHeader()->setStretchLastSection(true);
    table->verticalHeader()->setVisible(false);
    table->setColumnWidth(0, 220);
    table->setColumnWidth(1, 90);
    table->setColumnWidth(2, 180);
    table->setColumnWidth(3, 120);
    table->setColumnWidth(4, 180);
    layout->addWidget(table, 1);

    auto refreshTable = [table, &items] {
        table->setRowCount(items.size());
        for (int i = 0; i < items.size(); ++i) {
            const AmenityMenuItem &item = items[i];
            table->setItem(i, 0, new QTableWidgetItem(item.name));
            table->setItem(i, 1, new QTableWidgetItem(item.unit));
            table->setItem(i, 2, new QTableWidgetItem(item.category));
            table->setItem(i, 3, new QTableWidgetItem(
                               formatMoney(QString::number(item.price, 'f', 0)) + " VND"));
            table->setItem(i, 4, new QTableWidgetItem(
                               item.imagePath.isEmpty() ? "Chưa có ảnh" : item.imagePath));
            table->setItem(i, 5, new QTableWidgetItem("Hiển thị"));
        }
    };
    refreshTable();

    auto editItem = [&dialog, this, &items, &refreshTable](int index) {
        AmenityMenuItem item = index >= 0 ? items[index] : AmenityMenuItem{};
        bool ok = false;
        const QString name = QInputDialog::getText(
            &dialog, index >= 0 ? "Sửa đồ dùng" : "Thêm đồ dùng",
            "Tên mặt hàng:", QLineEdit::Normal, item.name, &ok).trimmed();
        if (!ok || name.isEmpty() || name.contains('|'))
            return;
        const QString unit = QInputDialog::getText(
            &dialog, "Đơn vị", "Ví dụ: chai, lon, gói, cái:",
            QLineEdit::Normal, item.unit.isEmpty() ? "cái" : item.unit, &ok).trimmed();
        if (!ok || unit.isEmpty() || unit.contains('|'))
            return;
        const QStringList categories = {"Đồ uống", "Đồ ăn nhẹ", "Vệ sinh cá nhân",
                                        "Tiện ích phòng", "Đồ ăn nhẹ & Tiện ích"};
        QString category;
        if (!chooseVisibleCard(&dialog, "Danh mục",
                               "Chọn danh mục:",
                               categories, category))
            return;
        const double price = QInputDialog::getDouble(
            &dialog, "Giá", "Giá bán:", item.price, 0, 100000000, 0, &ok);
        if (!ok)
            return;

        if (QMessageBox::question(&dialog, "Ảnh mặt hàng",
                                   "Bạn có muốn chọn ảnh cho mặt hàng này?",
                                   QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {
            QString safeName = name;
            safeName.replace(QRegularExpression("[^a-zA-Z0-9_-]"), "_");
            const QString imagePath = chooseAndStoreImage(
                &dialog, "Chọn ảnh mặt hàng",
                "amenity_" + safeName);
            if (!imagePath.isEmpty())
                item.imagePath = imagePath;
        }

        item.name = name;
        item.unit = unit;
        item.category = category;
        item.price = price;
        if (item.iconText.isEmpty()) item.iconText = "🛍";
        if (item.iconBg.isEmpty()) item.iconBg = "#E0E7FF";
        if (item.iconFg.isEmpty()) item.iconFg = "#134E68";

        if (index >= 0)
            items[index] = item;
        else
            items.append(item);
        saveAmenityMenu(items);
        refreshTable();
    };

    QHBoxLayout *buttons = new QHBoxLayout;
    QPushButton *add = new QPushButton("+ Thêm đồ dùng");
    QPushButton *edit = new QPushButton("Sửa");
    edit->setObjectName("SecondaryBtn");
    QPushButton *remove = new QPushButton("Xóa");
    remove->setObjectName("DangerBtn");
    QPushButton *close = new QPushButton("Đóng");
    close->setObjectName("SecondaryBtn");
    buttons->addWidget(add);
    buttons->addWidget(edit);
    buttons->addWidget(remove);
    buttons->addStretch();
    buttons->addWidget(close);
    layout->addLayout(buttons);

    QObject::connect(add, &QPushButton::clicked, &dialog, [&] { editItem(-1); });
    QObject::connect(edit, &QPushButton::clicked, &dialog, [&] {
        const int row = table->currentRow();
        if (row < 0) {
            QMessageBox::information(&dialog, "Chọn mặt hàng",
                                     "Hãy chọn một dòng cần sửa.");
            return;
        }
        editItem(row);
    });
    QObject::connect(remove, &QPushButton::clicked, &dialog, [&] {
        const int row = table->currentRow();
        if (row < 0) {
            QMessageBox::information(&dialog, "Chọn mặt hàng",
                                     "Hãy chọn một dòng cần xóa.");
            return;
        }
        if (QMessageBox::question(&dialog, "Xóa đồ dùng",
                                  "Bạn có chắc muốn xóa \"" + items[row].name + "\"?")
            != QMessageBox::Yes)
            return;
        items.removeAt(row);
        saveAmenityMenu(items);
        refreshTable();
    });
    QObject::connect(close, &QPushButton::clicked, &dialog, &QDialog::accept);
    dialog.exec();
}

void MainWindow::addService()
{
    bool ok = false;
    const QString id = QInputDialog::getText(this, "Thêm dịch vụ", "Mã dịch vụ:",
                                             QLineEdit::Normal, "", &ok).trimmed();
    if (!ok || id.isEmpty())
        return;
    const QString name = QInputDialog::getText(this, "Thêm dịch vụ", "Tên dịch vụ:",
                                               QLineEdit::Normal, "", &ok).trimmed();
    if (!ok || name.isEmpty())
        return;
    const QStringList types = {"ROOM_SERVICE", "HOUSEKEEPING", "AMENITY", "LAUNDRY",
                               "SPA", "RESTAURANT", "LUGGAGE", "LATE_CHECKOUT",
                               "CONCIERGE", "MOTORBIKE", "CAR_RENTAL",
                               "CHAUFFEUR", "RIDE", "SHUTTLE"};
    QString type;
    if (!chooseVisibleCard(this, "Thêm dịch vụ",
                           "Chọn loại dịch vụ:",
                           types, type))
        return;
    const double price = QInputDialog::getDouble(this, "Thêm dịch vụ",
                                                 "Đơn giá:", 0, 0, 100000000, 0, &ok);
    if (!ok)
        return;
    if (id.contains('|') || name.contains('|') || type.contains('|')) {
        QMessageBox::warning(this, "Dữ liệu không hợp lệ",
                             "Thông tin dịch vụ không được chứa ký tự |.");
        return;
    }
    QList<QStringList> rows = readPipeFile("services.txt");
    for (const QStringList &row : rows)
        if (!row.isEmpty() && row[0] == id) {
            QMessageBox::warning(this, "Trùng dữ liệu", "Mã dịch vụ đã tồn tại.");
            return;
        }
    rows.append({id, name, type, QString::number(price, 'f', 0), "1"});
    saveLines("services.txt", rows);
    refreshAll();
}

void MainWindow::editService()
{
    const int row = selectedRow(serviceTable);
    if (row < 0)
        return;
    const QString id = serviceTable->item(row, 0)->text();
    QList<QStringList> rows = readPipeFile("services.txt");
    for (QStringList &record : rows) {
        if (record.size() < 5 || record[0] != id)
            continue;
        bool ok = false;
        const QString name = QInputDialog::getText(this, "Sửa dịch vụ", "Tên:",
                                                   QLineEdit::Normal, record[1], &ok).trimmed();
        if (!ok)
            return;
        const double price = QInputDialog::getDouble(this, "Sửa dịch vụ", "Đơn giá:",
                                                     record[3].toDouble(), 0, 100000000,
                                                     0, &ok);
        if (!ok)
            return;
        const QStringList states = {"Tạm dừng", "Đang hoạt động"};
        QString state;
        if (!chooseVisibleCard(this, "Sửa dịch vụ",
                               "Chọn trạng thái:",
                               states, state))
            return;
        if (name.isEmpty() || name.contains('|')) {
            QMessageBox::warning(this, "Dữ liệu không hợp lệ", "Tên dịch vụ không hợp lệ.");
            return;
        }
        record[1] = name;
        record[3] = QString::number(price, 'f', 0);
        record[4] = state == "Đang hoạt động" ? "1" : "0";
        saveLines("services.txt", rows);
        refreshAll();
        return;
    }
}

void MainWindow::deleteService()
{
    const int row = selectedRow(serviceTable);
    if (row < 0)
        return;
    const QString id = serviceTable->item(row, 0)->text();
    if (QMessageBox::question(this, "Xóa dịch vụ",
                              "Xác nhận xóa dịch vụ này?")
        != QMessageBox::Yes)
        return;
    QList<QStringList> rows = readPipeFile("services.txt");
    for (int i = rows.size() - 1; i >= 0; --i)
        if (!rows[i].isEmpty() && rows[i][0] == id)
            rows.removeAt(i);
    saveLines("services.txt", rows);
    refreshAll();
}

void MainWindow::customerRequestService()
{
    if (currentCustomer.isEmpty()) {
        QMessageBox::information(this, "Dịch vụ", "Hãy đăng nhập tài khoản khách hàng.");
        return;
    }

    QList<QStringList> checkedInBookings;
    for (QStringList booking : readPipeFile("bookings.txt")) {
        if (booking.size() < 8 || booking[1] != currentCustomer)
            continue;
        normalizeBooking(booking);
        if (booking[6] == "1" && booking[7] == "1" && booking[12] != "1")
            checkedInBookings.append(booking);
    }
    if (checkedInBookings.isEmpty()) {
        QMessageBox::information(this, "Dịch vụ",
                                 "Bạn cần có phòng đang check-in để đặt dịch vụ.");
        return;
    }

    const QStringList hotelTypes = {
        "ROOM_SERVICE", "HOUSEKEEPING", "AMENITY", "LAUNDRY", "SPA",
        "RESTAURANT", "LUGGAGE", "LATE_CHECKOUT", "CONCIERGE"
    };
    const QList<QStringList> allServices = readPipeFile("services.txt");
    QList<QStringList> hotelServices;
    QList<QStringList> outsideServices;
    QString amenityServiceId = "9";
    for (const QStringList &svc : allServices) {
        if (svc.size() < 5 || svc[4] != "1")
            continue;
        if (svc[2] == "AMENITY") {
            amenityServiceId = svc[0];
            continue; // Displayed as full restaurant/cafe menu section below
        }
        if (hotelTypes.contains(svc[2]))
            hotelServices.append(svc);
        else
            outsideServices.append(svc);
    }

    QDialog dialog(this);
    dialog.setWindowTitle("Đặt dịch vụ & Menu đồ dùng thêm");
    dialog.resize(1020, 760);
    dialog.setStyleSheet("QDialog { background: #061522; }");
    QVBoxLayout *root = new QVBoxLayout(&dialog);
    root->setContentsMargins(22, 18, 22, 18);
    root->setSpacing(12);

    // Header
    QVBoxLayout *hdr = new QVBoxLayout;
    hdr->setSpacing(2);
    QLabel *title = new QLabel("Đặt dịch vụ & Đồ dùng thêm");
    title->setStyleSheet("font-size: 20px; font-weight: 800; color: #F4F8FB;");
    QLabel *sub = new QLabel("Tất cả phòng, dịch vụ và menu món ăn/nước uống đều hiển thị sẵn — chọn NHIỀU mục cùng lúc trong một lần gửi.");
    sub->setStyleSheet("color: #F4F8FB; font-size: 13px;");
    hdr->addWidget(title);
    hdr->addWidget(sub);
    root->addLayout(hdr);

    QScrollArea *scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setStyleSheet("QScrollArea { border: none; background: transparent; }");
    QWidget *body = new QWidget;
    body->setStyleSheet("background: transparent;");
    QVBoxLayout *bl = new QVBoxLayout(body);
    bl->setContentsMargins(2, 2, 10, 8);
    bl->setSpacing(16);

    // 1. Booking selector — ALL checked-in bookings visible directly on screen
    QFrame *bookingBox = new QFrame;
    bookingBox->setStyleSheet("QFrame { background: #0D2235; border: 1px solid #31536B; border-radius: 14px; }");
    QVBoxLayout *bkl = new QVBoxLayout(bookingBox);
    bkl->setContentsMargins(16, 14, 16, 14);
    bkl->setSpacing(10);
    QLabel *bkTitle = new QLabel("1. Chọn phòng đang lưu trú (có thể chọn nhiều phòng)");
    bkTitle->setStyleSheet("font-size: 14px; font-weight: 700; color: #F4F8FB; border: none; background: transparent;");
    bkl->addWidget(bkTitle);

    QGridLayout *bkGrid = new QGridLayout;
    bkGrid->setSpacing(10);
    QList<QCheckBox *> bookingChecks;
    const QList<QStringList> hotelsList = readPipeFile("hotels.txt");
    for (int i = 0; i < checkedInBookings.size(); ++i) {
        const QStringList &b = checkedInBookings[i];
        QString hotelName = b[2];
        for (const QStringList &h : hotelsList)
            if (h.size() >= 2 && h[0] == b[2]) { hotelName = h[1]; break; }
        QFrame *bCard = new QFrame;
        bCard->setStyleSheet("QFrame { background: #0D2235; border: 1px solid #31536B; border-radius: 10px; }");
        QHBoxLayout *bcl = new QHBoxLayout(bCard);
        bcl->setContentsMargins(12, 8, 12, 8);
        QCheckBox *chk = new QCheckBox(
            QString("Booking #%1  •  Phòng %2 (%3)  •  %4")
                .arg(b[0], b[3] == "0" ? "Chưa xếp" : b[3], b[11], hotelName));
        chk->setCursor(Qt::PointingHandCursor);
        chk->setStyleSheet("QCheckBox { font-weight: 600; color: #F4F8FB; background: transparent; border: none; }");
        if (i == 0) chk->setChecked(true);
        QObject::connect(chk, &QCheckBox::toggled, bCard, [bCard](bool checked) {
            bCard->setStyleSheet(checked
                ? "QFrame { background: #173E63; border: 2px solid #67E8F9; border-radius: 10px; }"
                : "QFrame { background: #0D2235; border: 1px solid #31536B; border-radius: 10px; }");
        });
        if (i == 0)
            bCard->setStyleSheet("QFrame { background: #173E63; border: 2px solid #67E8F9; border-radius: 10px; }");
        bcl->addWidget(chk);
        bkGrid->addWidget(bCard, i / 2, i % 2);
        bookingChecks.append(chk);
    }
    bkl->addLayout(bkGrid);
    bl->addWidget(bookingBox);

    // Track total live summary
    QLabel *footerSummary = new QLabel;
    footerSummary->setStyleSheet("font-size: 13px; font-weight: 700; color: #F4F8FB; border: none; background: transparent;");
    QLabel *footerTotal = new QLabel;
    footerTotal->setStyleSheet("font-size: 18px; font-weight: 800; color: #67E8F9; border: none; background: transparent;");

    // 2. Restaurant / Cafe Menu for Đồ dùng thêm (AMENITY)
    const QList<AmenityMenuItem> menuItems = loadAmenityMenu();
    QList<QuantityStepper> amenitySteppers;
    QList<QFrame *> amenityCards;
    QList<QLabel *> amenitySubtotals;

    std::function<void()> updateTotals;

    QFrame *menuBox = new QFrame;
    menuBox->setStyleSheet("QFrame { background: #0D2235; border: 1px solid #31536B; border-radius: 14px; }");
    QVBoxLayout *ml = new QVBoxLayout(menuBox);
    ml->setContentsMargins(16, 14, 16, 14);
    ml->setSpacing(10);

    QHBoxLayout *menuHeader = new QHBoxLayout;
    QVBoxLayout *mhLeft = new QVBoxLayout;
    mhLeft->setSpacing(2);
    QLabel *menuTitle = new QLabel("Menu đồ dùng thêm");
    menuTitle->setStyleSheet("font-size: 15px; font-weight: 800; color: #F4F8FB; border: none; background: transparent;");
    QLabel *menuSub = new QLabel("Thiết kế dạng menu quán ăn: nhập trực tiếp số lượng hoặc bấm dấu - / + cạnh từng món.");
    menuSub->setStyleSheet("font-size: 12px; color: #F4F8FB; border: none; background: transparent;");
    mhLeft->addWidget(menuTitle);
    mhLeft->addWidget(menuSub);
    QPushButton *resetMenuBtn = new QPushButton("Đặt lại menu (0)");
    resetMenuBtn->setCursor(Qt::PointingHandCursor);
    resetMenuBtn->setObjectName("SecondaryBtn");
    menuHeader->addLayout(mhLeft);
    menuHeader->addStretch();
    menuHeader->addWidget(resetMenuBtn);
    ml->addLayout(menuHeader);

    // Table header row for menu feel
    QFrame *menuColHeader = new QFrame;
    menuColHeader->setStyleSheet("QFrame { background: #0D2235; border: 1px solid #31536B; border-radius: 8px; }");
    QHBoxLayout *mchl = new QHBoxLayout(menuColHeader);
    mchl->setContentsMargins(12, 6, 12, 6);
    QLabel *ch1 = new QLabel("MÓN / SẢN PHẨM");
    QLabel *ch2 = new QLabel("ĐƠN GIÁ");
    QLabel *ch3 = new QLabel("SỐ LƯỢNG (- / NHẬP / +)");
    QLabel *ch4 = new QLabel("THÀNH TIỀN");
    for (QLabel *lbl : {ch1, ch2, ch3, ch4})
        lbl->setStyleSheet("font-size: 11px; font-weight: 700; color: #F4F8FB; border: none; background: transparent;");
    ch2->setFixedWidth(120); ch2->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    ch3->setFixedWidth(155); ch3->setAlignment(Qt::AlignCenter);
    ch4->setFixedWidth(120); ch4->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    mchl->addWidget(ch1, 1);
    mchl->addWidget(ch2);
    mchl->addWidget(ch3);
    mchl->addWidget(ch4);
    ml->addWidget(menuColHeader);

    QString lastCategory;
    for (int i = 0; i < menuItems.size(); ++i) {
        const AmenityMenuItem &item = menuItems[i];
        if (item.category != lastCategory) {
            lastCategory = item.category;
            QLabel *catLbl = new QLabel(lastCategory.toUpper());
            catLbl->setStyleSheet(
                "font-size: 11px; font-weight: 800; color: #67E8F9;"
                " padding-top: 4px; letter-spacing: 0.5px; border: none; background: transparent;");
            ml->addWidget(catLbl);
        }

        QFrame *rowCard = new QFrame;
        rowCard->setStyleSheet("QFrame { background: #0D2235; border: 1px solid #31536B; border-radius: 11px; }");
        QHBoxLayout *rl = new QHBoxLayout(rowCard);
        rl->setContentsMargins(12, 10, 12, 10);
        rl->setSpacing(12);

        QLabel *icon = new QLabel(item.iconText);
        icon->setFixedSize(44, 44);
        icon->setAlignment(Qt::AlignCenter);
        icon->setStyleSheet(QString(
            "background: %1; color: %2; border-radius: 11px; font-size: 20px; border: none;")
                                .arg(item.iconBg, item.iconFg));
        if (!item.imagePath.isEmpty()) {
            const QString resolvedImage = resolveImagePath(item.imagePath);
            if (!resolvedImage.isEmpty()) {
                icon->setPixmap(QPixmap(resolvedImage).scaled(
                    44, 44, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation));
                icon->setStyleSheet(
                    "background: #0D2235; border: 1px solid #31536B;"
                    "border-radius: 11px;");
            }
        }

        QVBoxLayout *nameCol = new QVBoxLayout;
        nameCol->setSpacing(2);
        QLabel *nameLbl = new QLabel(item.name);
        nameLbl->setStyleSheet("font-size: 14px; font-weight: 700; color: #F4F8FB; border: none; background: transparent;");
        QLabel *unitLbl = new QLabel("Đơn vị tính: " + item.unit);
        unitLbl->setStyleSheet("font-size: 12px; color: #F4F8FB; border: none; background: transparent;");
        nameCol->addWidget(nameLbl);
        nameCol->addWidget(unitLbl);

        QLabel *priceLbl = new QLabel(formatMoney(QString::number(item.price, 'f', 0)) + " VND");
        priceLbl->setFixedWidth(120);
        priceLbl->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
        priceLbl->setStyleSheet("font-size: 14px; font-weight: 700; color: #F4F8FB; border: none; background: transparent;");

        QLabel *subtotalLbl = new QLabel("0 VND");
        subtotalLbl->setFixedWidth(120);
        subtotalLbl->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
        subtotalLbl->setStyleSheet("font-size: 14px; font-weight: 700; color: #F4F8FB; border: none; background: transparent;");

        QuantityStepper stepper = createQuantityStepper(0, 0, 99, [&updateTotals](int) {
            if (updateTotals) updateTotals();
        });
        QWidget *stepWrap = new QWidget;
        stepWrap->setFixedWidth(155);
        stepWrap->setStyleSheet("background: transparent;");
        QHBoxLayout *swl = new QHBoxLayout(stepWrap);
        swl->setContentsMargins(0, 0, 0, 0);
        swl->setAlignment(Qt::AlignCenter);
        swl->addWidget(stepper.container);

        rl->addWidget(icon);
        rl->addLayout(nameCol, 1);
        rl->addWidget(priceLbl);
        rl->addWidget(stepWrap);
        rl->addWidget(subtotalLbl);

        ml->addWidget(rowCard);
        amenitySteppers.append(stepper);
        amenityCards.append(rowCard);
        amenitySubtotals.append(subtotalLbl);
    }

    QLabel *menuSubtotalBar = new QLabel("Tạm tính đồ dùng thêm: 0 món • 0 VND");
    menuSubtotalBar->setAlignment(Qt::AlignRight);
    menuSubtotalBar->setStyleSheet(
        "background: #0D2235; color: #67E8F9; border: 1px solid #31536B;"
        " border-radius: 9px; padding: 8px 14px;"
        " font-size: 13px; font-weight: 700;");
    ml->addWidget(menuSubtotalBar);
    bl->addWidget(menuBox);

    // 3. Other Services — ALL active services displayed directly with multi-select checkboxes + inline stepper
    struct ServiceRowUI {
        QStringList data;
        QString unit;
        QCheckBox *check;
        QFrame *card;
        QLabel *subtotal;
        QLineEdit *noteEdit;
        QSpinBox *quantityEdit;
    };
    QList<ServiceRowUI> serviceRows;

    auto unitForService = [](const QString &type) -> QString {
        if (type == "MOTORBIKE" || type == "CAR_RENTAL" || type == "SHUTTLE") return "ngày";
        if (type == "RIDE" || type == "CHAUFFEUR") return "giờ";
        return "yêu cầu";
    };

    auto addServiceSection = [&](const QString &sectionTitle, const QList<QStringList> &list) {
        if (list.isEmpty()) return;
        QFrame *box = new QFrame;
        box->setStyleSheet("QFrame { background: #0D2235; border: 1px solid #31536B; border-radius: 14px; }");
        QVBoxLayout *sl = new QVBoxLayout(box);
        sl->setContentsMargins(16, 14, 16, 14);
        sl->setSpacing(10);
        QLabel *st = new QLabel(sectionTitle);
        st->setStyleSheet("font-size: 14px; font-weight: 700; color: #F4F8FB; border: none; background: transparent;");
        sl->addWidget(st);

        QGridLayout *sg = new QGridLayout;
        sg->setSpacing(10);
        for (int i = 0; i < list.size(); ++i) {
            const QStringList &svc = list[i];
            const QString unit = unitForService(svc[2]);
            const double price = svc[3].toDouble();

            QFrame *card = new QFrame;
            card->setStyleSheet("QFrame { background: #0D2235; border: 1px solid #31536B; border-radius: 11px; }");
            QVBoxLayout *cl = new QVBoxLayout(card);
            cl->setContentsMargins(12, 10, 12, 10);
            cl->setSpacing(8);

            QCheckBox *chk = new QCheckBox(svc[1]);
            chk->setCursor(Qt::PointingHandCursor);
            chk->setText("+ " + svc[1]);
            chk->setMinimumHeight(26);
            chk->setStyleSheet(
                "QCheckBox { text-align: left; font-size: 13px; font-weight: 700;"
                " color: #F4F8FB; background: transparent; border: none;"
                " padding: 2px 0; }"
                "QCheckBox::indicator { width: 0px; height: 0px; }");
            QObject::connect(chk, &QCheckBox::toggled, chk, [chk](bool checked) {
                QString name = chk->text();
                name.remove(QRegularExpression("^[+✓] "));
                chk->setText((checked ? "✓ " : "+ ") + name);
            });

            QHBoxLayout *priceRow = new QHBoxLayout;
            QLabel *pr = new QLabel(price > 0
                ? formatMoney(svc[3]) + " VND / " + unit
                : "Miễn phí / theo thực tế");
            pr->setStyleSheet("font-size: 12px; color: #67E8F9; font-weight: 600; border: none; background: transparent;");
            QLabel *subLbl = new QLabel("");
            subLbl->setStyleSheet("font-size: 12px; color: #15803D; font-weight: 700; border: none; background: transparent;");
            priceRow->addWidget(pr);
            priceRow->addStretch();
            priceRow->addWidget(subLbl);

            QSpinBox *quantityEdit = nullptr;
            const bool transportService =
                svc[2] == "MOTORBIKE" || svc[2] == "CAR_RENTAL" ||
                svc[2] == "SHUTTLE" || svc[2] == "RIDE" || svc[2] == "CHAUFFEUR";
            if (transportService) {
                quantityEdit = new QSpinBox;
                quantityEdit->setRange(1, 365);
                quantityEdit->setValue(1);
                quantityEdit->setSuffix(
                    (svc[2] == "RIDE" || svc[2] == "CHAUFFEUR") ? " giờ" : " ngày");
                quantityEdit->setMinimumHeight(34);
                quantityEdit->setStyleSheet(
                    "QSpinBox { background: #091827; color: #F4F8FB;"
                    " border: 1px solid #31536B; border-radius: 8px; padding: 5px 8px; }"
                    "QSpinBox:focus { border: 1px solid #67E8F9; }");
                QObject::connect(quantityEdit, QOverload<int>::of(&QSpinBox::valueChanged),
                                 card, [&updateTotals](int) {
                    if (updateTotals) updateTotals();
                });
            }

            QLineEdit *serviceNote = new QLineEdit;
            serviceNote->setPlaceholderText(
                svc[2] == "RESTAURANT"
                    ? "Tên món, ngày giờ, số người..."
                    : (transportService
                           ? "Nhập yêu cầu, điểm đi/đến, lịch trình..."
                           : "Ghi chú yêu cầu cho nhân viên..."));
            serviceNote->setMinimumHeight(34);
            serviceNote->setStyleSheet(
                "QLineEdit { background: #0D2235; border: 1px solid #31536B;"
                " border-radius: 8px; padding: 6px 10px; color: #F4F8FB; }");

            QObject::connect(chk, &QCheckBox::toggled, card, [card, chk, &updateTotals](bool checked) {
                card->setStyleSheet(checked
                    ? "QFrame { background: #173E63; border: 2px solid #67E8F9; border-radius: 11px; }"
                    : "QFrame { background: #0D2235; border: 1px solid #31536B; border-radius: 11px; }");
                if (updateTotals) updateTotals();
            });

            cl->addWidget(chk);
            cl->addLayout(priceRow);
            if (quantityEdit) cl->addWidget(quantityEdit);
            cl->addWidget(serviceNote);
            sg->addWidget(card, i / 2, i % 2);
            serviceRows.append({svc, unit, chk, card, subLbl, serviceNote, quantityEdit});
        }
        sl->addLayout(sg);
        bl->addWidget(box);
    };

    addServiceSection("3. Dịch vụ trong khách sạn (chọn nhiều)", hotelServices);
    addServiceSection("4. Dịch vụ ngoài & Phương tiện (chọn nhiều)", outsideServices);

    // Note box
    QFrame *noteBox = new QFrame;
    noteBox->setStyleSheet("QFrame { background: #0D2235; border: 1px solid #31536B; border-radius: 14px; }");
    QHBoxLayout *nl = new QHBoxLayout(noteBox);
    nl->setContentsMargins(16, 12, 16, 12);
    QLabel *noteLbl = new QLabel("Ghi chú thêm:");
    noteLbl->setStyleSheet("font-weight: 700; color: #F4F8FB; border: none; background: transparent;");
    QLineEdit *noteEdit = new QLineEdit;
    noteEdit->setPlaceholderText("Ví dụ: ít đá, mang lên lúc 19:00, thêm khăn...");
    nl->addWidget(noteLbl);
    nl->addWidget(noteEdit, 1);
    bl->addWidget(noteBox);

    scroll->setWidget(body);
    root->addWidget(scroll, 1);

    // Sticky Footer
    QFrame *footer = new QFrame;
    footer->setStyleSheet("QFrame { background: #0D2235; border: 1px solid #31536B; border-radius: 14px; }");
    QHBoxLayout *fl = new QHBoxLayout(footer);
    fl->setContentsMargins(18, 12, 18, 12);
    QVBoxLayout *fCol = new QVBoxLayout;
    fCol->setSpacing(2);
    fCol->addWidget(footerSummary);
    fCol->addWidget(footerTotal);
    fl->addLayout(fCol);
    fl->addStretch();
    QPushButton *cancelBtn = new QPushButton("Đóng");
    cancelBtn->setObjectName("SecondaryBtn");
    cancelBtn->setMinimumHeight(42);
    QPushButton *submitBtn = new QPushButton("Gửi tất cả yêu cầu");
    submitBtn->setCursor(Qt::PointingHandCursor);
    submitBtn->setMinimumHeight(42);
    submitBtn->setMinimumWidth(190);
    fl->addWidget(cancelBtn);
    fl->addWidget(submitBtn);
    root->addWidget(footer);

    updateTotals = [&]() {
        int amenityQty = 0;
        double amenityTotal = 0;
        for (int i = 0; i < menuItems.size(); ++i) {
            const int q = qMax(0, amenitySteppers[i].value());
            const double line = q * menuItems[i].price;
            amenityQty += q;
            amenityTotal += line;
            amenitySubtotals[i]->setText(formatMoney(QString::number(line, 'f', 0)) + " VND");
            amenitySubtotals[i]->setStyleSheet(q > 0
                ? "font-size: 14px; font-weight: 800; color: #67E8F9; border: none; background: transparent;"
                : "font-size: 14px; font-weight: 600; color: #F4F8FB; border: none; background: transparent;");
            amenityCards[i]->setStyleSheet(q > 0
                ? "QFrame { background: #173E63; border: 2px solid #67E8F9; border-radius: 11px; }"
                : "QFrame { background: #0D2235; border: 1px solid #31536B; border-radius: 11px; }");
        }
        menuSubtotalBar->setText(QString("Tạm tính đồ dùng thêm: %1 món  •  %2 VND")
                                     .arg(amenityQty)
                                     .arg(formatMoney(QString::number(amenityTotal, 'f', 0))));

        int svcCount = 0;
        double svcTotal = 0;
        for (const auto &row : serviceRows) {
            const bool checked = row.check->isChecked();
            row.card->setStyleSheet(checked
                ? "QFrame { background: #173E63; border: 2px solid #67E8F9; border-radius: 11px; }"
                : "QFrame { background: #0D2235; border: 1px solid #31536B; border-radius: 11px; }");
            if (checked) {
                ++svcCount;
                const double quantity = row.quantityEdit ? row.quantityEdit->value() : 1.0;
                const double line = row.data[3].toDouble() * quantity;
                svcTotal += line;
                row.subtotal->setText(line > 0
                    ? formatMoney(QString::number(line, 'f', 0)) + " VND"
                    : "Đã chọn");
            } else {
                row.subtotal->setText("");
            }
        }

        int selectedBookings = 0;
        for (QCheckBox *c : bookingChecks) if (c->isChecked()) ++selectedBookings;
        const double perBooking = amenityTotal + svcTotal;
        const double grand = perBooking * qMax(0, selectedBookings);
        footerSummary->setText(QString("Đã chọn: %1 phòng  •  %2 món đồ dùng  •  %3 dịch vụ")
                                   .arg(selectedBookings).arg(amenityQty).arg(svcCount));
        footerTotal->setText("Tổng dự kiến: " + formatMoney(QString::number(grand, 'f', 0)) + " VND");
    };

    QObject::connect(resetMenuBtn, &QPushButton::clicked, &dialog, [&] {
        for (auto &st : amenitySteppers) st.setValue(0);
    });
    QObject::connect(cancelBtn, &QPushButton::clicked, &dialog, &QDialog::reject);

    QObject::connect(submitBtn, &QPushButton::clicked, &dialog, [&] {
        QStringList chosenBookings;
        for (int i = 0; i < bookingChecks.size(); ++i)
            if (bookingChecks[i]->isChecked())
                chosenBookings.append(checkedInBookings[i][0]);
        if (chosenBookings.isEmpty()) {
            QMessageBox::information(&dialog, "Dịch vụ", "Hãy chọn ít nhất 1 phòng đang lưu trú.");
            return;
        }
        const QString userNote = noteEdit->text().trimmed();
        if (userNote.contains('|')) {
            QMessageBox::warning(&dialog, "Dữ liệu không hợp lệ", "Ghi chú không được chứa ký tự |.");
            return;
        }

        int amenityQty = 0;
        double amenityTotal = 0;
        QStringList amenityDetails;
        for (int i = 0; i < menuItems.size(); ++i) {
            const int q = qMax(0, amenitySteppers[i].value());
            if (q <= 0) continue;
            amenityQty += q;
            amenityTotal += menuItems[i].price * q;
            amenityDetails.append(QString("%1 x %2 (%3 VND)")
                                      .arg(menuItems[i].name).arg(q)
                                      .arg(formatMoney(QString::number(menuItems[i].price, 'f', 0))));
        }

        int selectedServices = 0;
        for (const auto &row : serviceRows)
            if (row.check->isChecked()) ++selectedServices;

        if (amenityQty == 0 && selectedServices == 0) {
            QMessageBox::information(&dialog, "Dịch vụ",
                                     "Hãy chọn ít nhất 1 món đồ dùng thêm hoặc 1 dịch vụ.");
            return;
        }

        QList<QStringList> requests = readPipeFile("rentals.txt");
        int nextId = 1;
        for (const QStringList &r : requests)
            if (!r.isEmpty())
                nextId = qMax(nextId, r[0].toInt() + 1);
        const qint64 now = QDateTime::currentSecsSinceEpoch();
        int createdCount = 0;

        for (const QString &bId : chosenBookings) {
            if (amenityQty > 0) {
                QString note = amenityDetails.join(", ");
                if (!userNote.isEmpty()) note += " | Ghi chú: " + userNote;
                note.replace('|', ';');
                requests.append({QString::number(nextId++), bId, amenityServiceId, currentCustomer,
                                 "0", "0.0", "0",
                                 QString::number(amenityTotal, 'f', 0), "0",
                                 QString::number(amenityQty, 'f', 1), "món", note,
                                 QString::number(now)});
                ++createdCount;
            }
            for (const auto &row : serviceRows) {
                if (!row.check->isChecked()) continue;
                const double unitPrice = row.data[3].toDouble();
                const double quantity = row.quantityEdit ? row.quantityEdit->value() : 1.0;
                const double total = unitPrice * quantity;
                QString serviceNote = row.noteEdit->text().trimmed();
                if (!serviceNote.isEmpty())
                    serviceNote = "Yêu cầu: " + serviceNote;
                if (!userNote.isEmpty()) {
                    if (!serviceNote.isEmpty()) serviceNote += " | ";
                    serviceNote += "Ghi chú chung: " + userNote;
                }
                requests.append({QString::number(nextId++), bId, row.data[0], currentCustomer,
                                 "0", "0.0", QString::number(unitPrice, 'f', 0),
                                 QString::number(total, 'f', 0), "0",
                                 QString::number(quantity, 'f', 1), row.unit, serviceNote,
                                 QString::number(now)});
                ++createdCount;
            }
        }

        saveLines("rentals.txt", requests);
        refreshAll();
        QMessageBox::information(&dialog, "Đặt dịch vụ thành công",
                                 QString("Đã gửi %1 yêu cầu dịch vụ/đồ dùng thêm.").arg(createdCount));
        dialog.accept();
    });

    updateTotals();
    dialog.exec();
}

void MainWindow::customerCare()
{
    if (currentCustomer.isEmpty()) {
        QMessageBox::information(this, "Chăm sóc khách hàng",
                                 "Hãy đăng nhập tài khoản khách hàng trước.");
        return;
    }

    QStringList bookingChoices;
    for (QStringList booking : readPipeFile("bookings.txt")) {
        if (booking.size() < 8 || booking[1] != currentCustomer)
            continue;
        normalizeBooking(booking);
        if (booking[6] != "1" || booking[7] != "1" || booking[12] == "1")
            continue;
        QString hotelName = booking[2];
        for (const QStringList &hotel : readPipeFile("hotels.txt"))
            if (hotel.size() >= 2 && hotel[0] == booking[2]) {
                hotelName = hotel[1];
                break;
            }
        bookingChoices.append(QString("Booking #%1 | %2 | Phòng %3")
                                  .arg(booking[0], hotelName, booking[3]));
    }
    if (bookingChoices.isEmpty()) {
        QMessageBox::information(this, "Chăm sóc khách hàng",
            "Tính năng này chỉ dùng được khi bạn có booking đang check-in.");
        return;
    }

    QString bookingChoice;
    if (!chooseVisibleCard(this, "Chọn booking",
                           "Chọn booking đang lưu trú:",
                           bookingChoices, bookingChoice))
        return;
    const QString bookingId = bookingChoice.section('|', 0, 0).mid(9).trimmed();
    QString hotelId;
    for (QStringList booking : readPipeFile("bookings.txt"))
        if (booking.size() >= 3 && booking[0] == bookingId)
            hotelId = booking[2];

    QStringList employees;
    for (const QStringList &employee : readPipeFile("employees.txt"))
        if (employee.size() >= 5 && employee[4] == hotelId)
            employees.append(QString("%1 | %2 | %3")
                                 .arg(employee[2], employee[3], employee[0]));
    if (employees.isEmpty()) {
        QMessageBox::information(this, "Chăm sóc khách hàng",
            "Khách sạn này chưa có tài khoản nhân viên lễ tân.");
        return;
    }

    QString action;
    if (!chooseVisibleCard(this, "Chăm sóc khách hàng",
                           "Chọn cách liên hệ:",
                           {"Gọi điện", "Nhắn tin"}, action))
        return;
    if (action == "Gọi điện") {
        QStringList contacts;
        for (const QString &employee : employees)
            contacts.append(employee.section('|', 0, 1).trimmed());
        QMessageBox::information(this, "Nhân viên lễ tân",
                                 "Số điện thoại nhân viên phụ trách:\n\n" +
                                 contacts.join('\n'));
        return;
    }

    QString employeeChoice;
    if (!chooseVisibleCard(this, "Chọn nhân viên",
                           "Chọn nhân viên để nhắn tin:",
                           employees, employeeChoice))
        return;
    const QString employeeUsername = employeeChoice.section('|', 2, 2).trimmed();

    QDialog dialog(this);
    dialog.setWindowTitle("Trò chuyện với chăm sóc khách hàng");
    dialog.resize(760, 560);
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    QLabel *heading = new QLabel("Trao đổi với " + employeeChoice.section('|', 0, 0).trimmed());
    heading->setWordWrap(true);
    heading->setStyleSheet("font-size: 18px; font-weight: 700; color: #F4F8FB;");
    QScrollArea *historyScroll = new QScrollArea;
    historyScroll->setWidgetResizable(true);
    historyScroll->setStyleSheet(
        "background: #0D2235; border: 1px solid #31536B; border-radius: 12px;");
    QWidget *history = new QWidget;
    history->setStyleSheet("background: #0D2235;");
    QVBoxLayout *historyLayout = new QVBoxLayout(history);
    historyLayout->setContentsMargins(14, 14, 14, 14);
    historyLayout->setSpacing(10);
    historyLayout->addStretch();
    historyScroll->setWidget(history);
    QLineEdit *message = new QLineEdit;
    message->setPlaceholderText("Nhập tin nhắn tiếng Việt…");
    QPushButton *send = new QPushButton("Gửi tin nhắn");
    QHBoxLayout *composer = new QHBoxLayout;
    composer->addWidget(message, 1);
    composer->addWidget(send);
    QGridLayout *quickReplies = new QGridLayout;
    quickReplies->setHorizontalSpacing(8);
    quickReplies->setVerticalSpacing(8);
    int quickIndex = 0;
    for (const QString reply : {"Tôi cần hỗ trợ", "Đã rõ, cảm ơn", "Tôi cần nhân viên đến phòng"}) {
        QPushButton *quick = new QPushButton(reply);
        quick->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
        quick->setMinimumHeight(38);
        quick->setStyleSheet(
            "background: #EAFBFF; color: #4454C4; border: none;"
            "border-radius: 14px; padding: 8px 14px;");
        QObject::connect(quick, &QPushButton::clicked, message, [message, reply] {
            message->setText(reply);
        });
        quickReplies->addWidget(quick, quickIndex / 2, quickIndex % 2);
        ++quickIndex;
    }
    layout->addWidget(heading);
    layout->addWidget(historyScroll, 1);
    layout->addLayout(quickReplies);
    layout->addLayout(composer);

    auto reloadHistory = [history, historyLayout, historyScroll,
                          employeeUsername, this] {
        while (historyLayout->count() > 0) {
            QLayoutItem *item = historyLayout->takeAt(0);
            if (item->widget())
                delete item->widget();
            delete item;
        }

        const QString chatPath = dataFilePath("support_chats.txt");
        QFile chatFile(chatPath);
        if (!chatFile.open(QIODevice::ReadWrite | QIODevice::Text))
            return;

        QStringList lines;
        QTextStream readStream(&chatFile);
        while (!readStream.atEnd()) {
            QString line = readStream.readLine();
            QStringList fields = line.split('\t');
            if (fields.size() >= 5 && fields[0] == currentCustomer &&
                fields[1] == employeeUsername && fields[2] != currentCustomer) {
                if (fields.size() < 6)
                    fields.append("1");
                else
                    fields[5] = "1";
                line = fields.join('\t');
            }
            lines.append(line);
        }
        chatFile.resize(0);
        chatFile.seek(0);
        QTextStream writeStream(&chatFile);
        for (const QString &line : lines)
            writeStream << line << '\n';
        chatFile.close();

        if (!chatFile.open(QIODevice::ReadOnly | QIODevice::Text))
            return;
        QTextStream stream(&chatFile);
        while (!stream.atEnd()) {
            const QStringList fields = stream.readLine().split('\t');
            if (fields.size() < 5 || fields[0] != currentCustomer ||
                fields[1] != employeeUsername)
                continue;
            const bool mine = fields[2] == currentCustomer;
            QFrame *bubble = new QFrame(history);
            bubble->setMinimumWidth(260);
            bubble->setMaximumWidth(520);
            bubble->setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Preferred);
            bubble->setStyleSheet(mine
                ? "background: #5668D9; border-radius: 14px;"
                : "background: #26455F; border-radius: 14px;");
            QVBoxLayout *bubbleLayout = new QVBoxLayout(bubble);
            bubbleLayout->setContentsMargins(14, 10, 14, 10);
            bubbleLayout->setSpacing(5);
            QLabel *body = new QLabel(fields[4]);
            body->setWordWrap(true);
            body->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
            body->setStyleSheet(mine
                ? "color: #F4F8FB; background: transparent;"
                : "color: #F4F8FB; background: transparent;");
            QLabel *meta = new QLabel(fields[3]);
            meta->setWordWrap(true);
            meta->setStyleSheet(mine
                ? "color: #DDE3FF; background: transparent; font-size: 10px;"
                : "color: #F4F8FB; background: transparent; font-size: 10px;");
            bubbleLayout->addWidget(body);
            bubbleLayout->addWidget(meta, 0, Qt::AlignRight);
            historyLayout->addWidget(bubble, 0,
                                     mine ? Qt::AlignRight : Qt::AlignLeft);
        }
        historyLayout->addStretch();
        QTimer::singleShot(0, historyScroll, [historyScroll] {
            historyScroll->verticalScrollBar()->setValue(
                historyScroll->verticalScrollBar()->maximum());
        });
        updateSupportUnreadBadge();
    };
    auto appendMessage = [this, history, message, employeeUsername, reloadHistory] {
        QString text = message->text().trimmed();
        text.replace('\t', ' ');
        text.replace('\n', ' ');
        text.replace('\r', ' ');
        if (text.isEmpty())
            return;
        QFile file(dataFilePath("support_chats.txt"));
        if (!file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
            QMessageBox::warning(this, "Chăm sóc khách hàng", "Không thể lưu tin nhắn.");
            return;
        }
        QTextStream stream(&file);
        stream << currentCustomer << '\t' << employeeUsername << '\t'
               << currentCustomer << '\t'
               << QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss")
               << '\t' << text << '\t' << '0' << '\n';
        message->clear();
        reloadHistory();
    };
    connect(send, &QPushButton::clicked, &dialog, appendMessage);
    connect(message, &QLineEdit::returnPressed, &dialog, appendMessage);
    reloadHistory();
    QTimer *pollTimer = new QTimer(&dialog);
    QObject::connect(pollTimer, &QTimer::timeout, &dialog, reloadHistory);
    pollTimer->start(1500);
    dialog.exec();
}

void MainWindow::customerCancelService()
{
    if (currentCustomer.isEmpty())
        return;
    QList<QStringList> requests = readPipeFile("rentals.txt");
    const QList<QStringList> services = readPipeFile("services.txt");
    QStringList choices;
    for (const QStringList &request : requests) {
        if (request.size() < 9 || request[3] != currentCustomer ||
            (request[8] != "0" && request[8] != "1"))
            continue;
        QString serviceName = "Dịch vụ #" + request[2];
        for (const QStringList &service : services)
            if (service.size() >= 2 && service[0] == request[2]) {
                serviceName = service[1];
                break;
            }
        choices.append(QString("#%1 | %2 | %3 VND | %4")
                           .arg(request[0], serviceName,
                                formatMoney(request.value(7)),
                                request[8] == "0" ? "Chờ xác nhận" : "Đã xác nhận"));
    }
    if (choices.isEmpty()) {
        QMessageBox::information(this, "Yêu cầu dịch vụ",
                                 "Không có dịch vụ nào còn có thể hủy.");
        return;
    }
    QString choice;
    if (!chooseVisibleCard(this, "Hủy dịch vụ",
                           "Chọn một yêu cầu cần hủy:",
                           choices, choice))
        return;
    const QString id = choice.section('|', 0, 0).remove('#').trimmed();
    if (QMessageBox::question(this, "Xác nhận hủy",
                              "Bạn muốn hủy yêu cầu dịch vụ này?") != QMessageBox::Yes)
        return;
    for (QStringList &request : requests)
        if (request.size() >= 9 && request[0] == id &&
            request[3] == currentCustomer &&
            (request[8] == "0" || request[8] == "1")) {
            request[8] = "3";
            saveLines("rentals.txt", requests);
            refreshAll();
            QMessageBox::information(this, "Yêu cầu dịch vụ", "Đã hủy yêu cầu dịch vụ.");
            return;
        }
}

void MainWindow::employeeChatInbox()
{
    if (currentEmployee.isEmpty() || currentAdmin) {
        QMessageBox::information(this, "Hộp thư CSKH",
                                 "Hãy đăng nhập bằng tài khoản nhân viên.");
        return;
    }
    QStringList conversations;
    QHash<QString, int> unreadByCustomer;
    QHash<QString, QString> latestMessageByCustomer;
    QHash<QString, QString> latestTimeByCustomer;
    QFile file(dataFilePath("support_chats.txt"));
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream stream(&file);
        while (!stream.atEnd()) {
            const QStringList fields = stream.readLine().split('\t');
            if (fields.size() < 5 || fields[1] != currentEmployee)
                continue;
            const QString customer = fields[0];
            if (fields[2] != currentEmployee &&
                (fields.size() < 6 || fields[5] != "1"))
                unreadByCustomer[customer]++;
            latestMessageByCustomer[customer] = fields[4];
            latestTimeByCustomer[customer] = fields[3];
            if (!conversations.contains(customer))
                conversations.append(customer);
        }
    }
    if (conversations.isEmpty()) {
        QMessageBox::information(this, "Hộp thư CSKH", "Chưa có tin nhắn khách hàng.");
        return;
    }
    QDialog inboxDialog(this);
    inboxDialog.setWindowTitle("Hộp thư chăm sóc khách hàng");
    inboxDialog.resize(760, 580);
    inboxDialog.setStyleSheet("QDialog { background: #061522; }");
    QVBoxLayout *inboxLayout = new QVBoxLayout(&inboxDialog);
    inboxLayout->setContentsMargins(22, 18, 22, 18);
    inboxLayout->setSpacing(12);
    QLabel *inboxTitle = new QLabel("Cuộc trò chuyện với khách hàng");
    inboxTitle->setStyleSheet("font-size: 20px; font-weight: 800; color: #F4F8FB;");
    QLabel *inboxSub = new QLabel("Chọn một cuộc trò chuyện để xem toàn bộ tin nhắn và phản hồi.");
    inboxSub->setStyleSheet("color: #F4F8FB;");
    inboxLayout->addWidget(inboxTitle);
    inboxLayout->addWidget(inboxSub);

    QScrollArea *inboxScroll = new QScrollArea;
    inboxScroll->setWidgetResizable(true);
    inboxScroll->setStyleSheet("QScrollArea { border: none; background: transparent; }");
    QWidget *inboxBody = new QWidget;
    inboxBody->setStyleSheet("background: transparent;");
    QVBoxLayout *inboxBodyLayout = new QVBoxLayout(inboxBody);
    inboxBodyLayout->setContentsMargins(2, 2, 8, 2);
    inboxBodyLayout->setSpacing(10);
    QString selectedCustomer;

    for (const QString &customer : conversations) {
        const int unread = unreadByCustomer.value(customer);
        QFrame *conversationCard = new QFrame;
        conversationCard->setCursor(Qt::PointingHandCursor);
        conversationCard->setStyleSheet(unread > 0
            ? "QFrame { background: #FEF2F2; border: 2px solid #EF4444; border-radius: 12px; }"
            : "QFrame { background: #0D2235; border: 1px solid #31536B; border-radius: 12px; }");
        QHBoxLayout *cardLayout = new QHBoxLayout(conversationCard);
        cardLayout->setContentsMargins(14, 12, 14, 12);

        QLabel *avatar = new QLabel(customer.left(1).toUpper());
        avatar->setFixedSize(46, 46);
        avatar->setAlignment(Qt::AlignCenter);
        avatar->setStyleSheet(
            "background: #67E8F9; color: #F4F8FB; border-radius: 23px;"
            "font-size: 18px; font-weight: 800;");
        QVBoxLayout *textCol = new QVBoxLayout;
        QLabel *name = new QLabel(customer);
        name->setStyleSheet("font-size: 14px; font-weight: 800; color: #F4F8FB; background: transparent; border: none;");
        QLabel *latest = new QLabel(latestMessageByCustomer.value(customer));
        latest->setWordWrap(true);
        latest->setStyleSheet("font-size: 12px; color: #F4F8FB; background: transparent; border: none;");
        QLabel *time = new QLabel(latestTimeByCustomer.value(customer));
        time->setStyleSheet("font-size: 11px; color: #F4F8FB; background: transparent; border: none;");
        textCol->addWidget(name);
        textCol->addWidget(latest);
        textCol->addWidget(time);
        cardLayout->addWidget(avatar);
        cardLayout->addLayout(textCol, 1);

        if (unread > 0) {
            QLabel *badge = new QLabel(QString::number(unread));
            badge->setFixedSize(30, 30);
            badge->setAlignment(Qt::AlignCenter);
            badge->setStyleSheet(
                "background: #DC2626; color: #F4F8FB; border-radius: 15px;"
                "font-size: 12px; font-weight: 800;");
            cardLayout->addWidget(badge);
        }
        QPushButton *openCard = new QPushButton("Mở");
        openCard->setFixedHeight(36);
        openCard->setStyleSheet(
            "QPushButton { background: #67E8F9; color: #F4F8FB; border: none;"
            " border-radius: 8px; padding: 6px 14px; font-weight: 700; }"
            "QPushButton:hover { background: #134E68; }");
        cardLayout->addWidget(openCard);
        QObject::connect(openCard, &QPushButton::clicked, &inboxDialog,
                         [&inboxDialog, &selectedCustomer, customer] {
            selectedCustomer = customer;
            inboxDialog.accept();
        });
        inboxBodyLayout->addWidget(conversationCard);
    }
    inboxBodyLayout->addStretch();
    inboxScroll->setWidget(inboxBody);
    inboxLayout->addWidget(inboxScroll, 1);
    QPushButton *closeInbox = new QPushButton("Đóng");
    closeInbox->setObjectName("SecondaryBtn");
    inboxLayout->addWidget(closeInbox, 0, Qt::AlignRight);
    QObject::connect(closeInbox, &QPushButton::clicked, &inboxDialog, &QDialog::reject);
    if (inboxDialog.exec() != QDialog::Accepted || selectedCustomer.isEmpty())
        return;
    const QString customerUsername = selectedCustomer;

    QDialog dialog(this);
    dialog.setWindowTitle("Chăm sóc khách hàng · " + customerUsername);
    dialog.resize(760, 560);
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    QLabel *heading = new QLabel("Cuộc trò chuyện với " + customerUsername);
    heading->setWordWrap(true);
    heading->setStyleSheet("font-size: 18px; font-weight: 700; color: #F4F8FB;");
    QScrollArea *historyScroll = new QScrollArea;
    historyScroll->setWidgetResizable(true);
    historyScroll->setStyleSheet(
        "background: #0D2235; border: 1px solid #31536B; border-radius: 12px;");
    QWidget *history = new QWidget;
    history->setStyleSheet("background: #0D2235;");
    QVBoxLayout *historyLayout = new QVBoxLayout(history);
    historyLayout->setContentsMargins(14, 14, 14, 14);
    historyLayout->setSpacing(10);
    historyLayout->addStretch();
    historyScroll->setWidget(history);
    QLineEdit *message = new QLineEdit;
    message->setPlaceholderText("Nhập nội dung trả lời…");
    QPushButton *send = new QPushButton("Gửi trả lời");
    QHBoxLayout *composer = new QHBoxLayout;
    composer->addWidget(message, 1);
    composer->addWidget(send);
    QGridLayout *quickReplies = new QGridLayout;
    quickReplies->setHorizontalSpacing(8);
    quickReplies->setVerticalSpacing(8);
    int quickIndex = 0;
    for (const QString reply : {"Đã ghi nhận yêu cầu", "Nhân viên sẽ hỗ trợ ngay", "Xin quý khách vui lòng đợi"}) {
        QPushButton *quick = new QPushButton(reply);
        quick->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
        quick->setMinimumHeight(38);
        quick->setStyleSheet(
            "background: #EAFBFF; color: #4454C4; border: none;"
            "border-radius: 14px; padding: 8px 14px;");
        QObject::connect(quick, &QPushButton::clicked, message, [message, reply] {
            message->setText(reply);
        });
        quickReplies->addWidget(quick, quickIndex / 2, quickIndex % 2);
        ++quickIndex;
    }
    layout->addWidget(heading);
    layout->addWidget(historyScroll, 1);
    layout->addLayout(quickReplies);
    layout->addLayout(composer);

    auto reloadHistory = [history, historyLayout, historyScroll,
                          customerUsername, this] {
        while (historyLayout->count() > 0) {
            QLayoutItem *item = historyLayout->takeAt(0);
            if (item->widget())
                delete item->widget();
            delete item;
        }

        const QString chatPath = dataFilePath("support_chats.txt");
        QFile chatFile(chatPath);
        if (!chatFile.open(QIODevice::ReadWrite | QIODevice::Text))
            return;
        QStringList lines;
        QTextStream readStream(&chatFile);
        while (!readStream.atEnd()) {
            QString line = readStream.readLine();
            QStringList fields = line.split('\t');
            if (fields.size() >= 5 && fields[0] == customerUsername &&
                fields[1] == currentEmployee && fields[2] != currentEmployee) {
                if (fields.size() < 6)
                    fields.append("1");
                else
                    fields[5] = "1";
                line = fields.join('\t');
            }
            lines.append(line);
        }
        chatFile.resize(0);
        chatFile.seek(0);
        QTextStream writeStream(&chatFile);
        for (const QString &line : lines)
            writeStream << line << '\n';
        chatFile.close();

        if (!chatFile.open(QIODevice::ReadOnly | QIODevice::Text))
            return;
        QTextStream stream(&chatFile);
        while (!stream.atEnd()) {
            const QStringList fields = stream.readLine().split('\t');
            if (fields.size() < 5 || fields[0] != customerUsername ||
                fields[1] != currentEmployee)
                continue;
            const bool mine = fields[2] == currentEmployee;
            QFrame *bubble = new QFrame(history);
            bubble->setMinimumWidth(260);
            bubble->setMaximumWidth(520);
            bubble->setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Preferred);
            bubble->setStyleSheet(mine
                ? "background: #5668D9; border-radius: 14px;"
                : "background: #26455F; border-radius: 14px;");
            QVBoxLayout *bubbleLayout = new QVBoxLayout(bubble);
            bubbleLayout->setContentsMargins(14, 10, 14, 10);
            bubbleLayout->setSpacing(5);
            QLabel *body = new QLabel(fields[4]);
            body->setWordWrap(true);
            body->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
            body->setStyleSheet(mine
                ? "color: #F4F8FB; background: transparent;"
                : "color: #F4F8FB; background: transparent;");
            QLabel *meta = new QLabel(fields[3]);
            meta->setWordWrap(true);
            meta->setStyleSheet(mine
                ? "color: #DDE3FF; background: transparent; font-size: 10px;"
                : "color: #F4F8FB; background: transparent; font-size: 10px;");
            bubbleLayout->addWidget(body);
            bubbleLayout->addWidget(meta, 0, Qt::AlignRight);
            historyLayout->addWidget(bubble, 0,
                                     mine ? Qt::AlignRight : Qt::AlignLeft);
        }
        historyLayout->addStretch();
        QTimer::singleShot(0, historyScroll, [historyScroll] {
            historyScroll->verticalScrollBar()->setValue(
                historyScroll->verticalScrollBar()->maximum());
        });
        updateSupportUnreadBadge();
    };
    auto appendMessage = [this, message, customerUsername, reloadHistory] {
        QString text = message->text().trimmed();
        text.replace('\t', ' ');
        text.replace('\n', ' ');
        text.replace('\r', ' ');
        if (text.isEmpty())
            return;
        QFile chatFile(dataFilePath("support_chats.txt"));
        if (!chatFile.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
            QMessageBox::warning(this, "Hộp thư CSKH", "Không thể lưu tin nhắn.");
            return;
        }
        QTextStream stream(&chatFile);
        stream << customerUsername << '\t' << currentEmployee << '\t'
               << currentEmployee << '\t'
               << QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss")
               << '\t' << text << '\t' << '0' << '\n';
        message->clear();
        reloadHistory();
    };
    connect(send, &QPushButton::clicked, &dialog, appendMessage);
    connect(message, &QLineEdit::returnPressed, &dialog, appendMessage);
    reloadHistory();
    QTimer *pollTimer = new QTimer(&dialog);
    QObject::connect(pollTimer, &QTimer::timeout, &dialog, reloadHistory);
    pollTimer->start(1500);
    dialog.exec();
}

void MainWindow::updateOwnAccount()
{
    const bool customerAccount = !currentCustomer.isEmpty();
    const bool employeeAccount = !currentEmployee.isEmpty() && !currentAdmin;
    if (!currentAdmin && !customerAccount && !employeeAccount) {
        QMessageBox::information(this, "Tài khoản",
                                 "Hãy đăng nhập trước khi cập nhật tài khoản.");
        return;
    }

    const QString roleFile = currentAdmin ? "admin.txt"
                           : (customerAccount ? "customers.txt" : "employees.txt");
    const QString username = currentAdmin ? "admin"
                           : (customerAccount ? currentCustomer : currentEmployee);

    QList<QStringList> accounts = readPipeFile(roleFile);
    QStringList account;
    if (currentAdmin) {
        account = accounts.isEmpty()
            ? QStringList({"admin", "123", "Quản trị viên", "0900000000"})
            : accounts[0];
    } else {
        for (const QStringList &row : accounts)
            if (row.size() >= 4 && row[0] == username) {
                account = row;
                break;
            }
    }
    if (account.size() < 4) {
        QMessageBox::warning(this, "Tài khoản",
                             "Không tìm thấy hồ sơ tài khoản.");
        return;
    }

    QDialog dialog(this);
    dialog.setWindowTitle("Cập nhật tài khoản");
    dialog.resize(520, 430);
    dialog.setStyleSheet("QDialog { background: #061522; }");
    QVBoxLayout *root = new QVBoxLayout(&dialog);
    root->setContentsMargins(24, 20, 24, 20);
    root->setSpacing(14);

    QLabel *title = new QLabel("Cập nhật thông tin tài khoản");
    title->setStyleSheet("font-size: 20px; font-weight: 800; color: #F4F8FB;");
    QLabel *subtitle = new QLabel(
        "Cập nhật họ tên, số điện thoại và mật khẩu tại một màn hình.");
    subtitle->setWordWrap(true);
    subtitle->setStyleSheet("color: #F4F8FB;");
    root->addWidget(title);
    root->addWidget(subtitle);

    QFrame *formCard = new QFrame;
    formCard->setStyleSheet(
        "QFrame { background: #0D2235; border: 1px solid #31536B; border-radius: 14px; }");
    QFormLayout *form = new QFormLayout(formCard);
    form->setContentsMargins(18, 16, 18, 16);
    form->setSpacing(12);

    QLineEdit *nameEdit = new QLineEdit(account[2]);
    nameEdit->setMinimumHeight(38);
    QLineEdit *phoneEdit = new QLineEdit(account[3]);
    phoneEdit->setMinimumHeight(38);
    QLineEdit *oldPasswordEdit = new QLineEdit;
    oldPasswordEdit->setEchoMode(QLineEdit::Password);
    oldPasswordEdit->setPlaceholderText("Nhập mật khẩu hiện tại");
    oldPasswordEdit->setMinimumHeight(38);
    QLineEdit *newPasswordEdit = new QLineEdit;
    newPasswordEdit->setEchoMode(QLineEdit::Password);
    newPasswordEdit->setPlaceholderText("Để trống nếu không đổi mật khẩu");
    newPasswordEdit->setMinimumHeight(38);
    QLineEdit *confirmPasswordEdit = new QLineEdit;
    confirmPasswordEdit->setEchoMode(QLineEdit::Password);
    confirmPasswordEdit->setPlaceholderText("Nhập lại mật khẩu mới");
    confirmPasswordEdit->setMinimumHeight(38);

    form->addRow("Họ và tên:", nameEdit);
    form->addRow("Số điện thoại:", phoneEdit);
    form->addRow("Mật khẩu cũ:", oldPasswordEdit);
    form->addRow("Mật khẩu mới:", newPasswordEdit);
    form->addRow("Xác nhận mật khẩu:", confirmPasswordEdit);
    root->addWidget(formCard);

    QHBoxLayout *buttons = new QHBoxLayout;
    buttons->addStretch();
    QPushButton *cancel = new QPushButton("Hủy");
    cancel->setObjectName("SecondaryBtn");
    cancel->setMinimumHeight(40);
    QPushButton *save = new QPushButton("Lưu thay đổi");
    save->setMinimumHeight(40);
    buttons->addWidget(cancel);
    buttons->addWidget(save);
    root->addLayout(buttons);

    QObject::connect(cancel, &QPushButton::clicked, &dialog, &QDialog::reject);
    QObject::connect(save, &QPushButton::clicked, &dialog, [&] {
        const QString name = nameEdit->text().trimmed();
        const QString phone = phoneEdit->text().trimmed();
        const QString oldPassword = oldPasswordEdit->text();
        const QString newPassword = newPasswordEdit->text();
        const QString confirmPassword = confirmPasswordEdit->text();

        if (name.isEmpty() || name.contains('|') || phone.contains('|')) {
            QMessageBox::warning(&dialog, "Tài khoản",
                                 "Họ tên và số điện thoại không hợp lệ.");
            return;
        }
        if (oldPassword.isEmpty()) {
            QMessageBox::warning(&dialog, "Tài khoản",
                                 "Vui lòng nhập mật khẩu cũ để xác nhận.");
            return;
        }
        if (oldPassword != account[1]) {
            QMessageBox::warning(&dialog, "Tài khoản",
                                 "Mật khẩu cũ không chính xác.");
            return;
        }
        if (!newPassword.isEmpty()) {
            if (newPassword.contains('|')) {
                QMessageBox::warning(&dialog, "Tài khoản",
                                     "Mật khẩu không hợp lệ.");
                return;
            }
            if (newPassword != confirmPassword) {
                QMessageBox::warning(&dialog, "Tài khoản",
                                     "Mật khẩu mới và xác nhận mật khẩu không khớp.");
                return;
            }
        } else if (!confirmPassword.isEmpty()) {
            QMessageBox::warning(&dialog, "Tài khoản",
                                 "Vui lòng nhập mật khẩu mới.");
            return;
        }

        account[2] = name;
        account[3] = phone;
        if (!newPassword.isEmpty())
            account[1] = newPassword;

        if (currentAdmin) {
            saveLines("admin.txt", {account});
        } else {
            QList<QStringList> rows = readPipeFile(roleFile);
            for (QStringList &row : rows)
                if (row.size() >= 4 && row[0] == username) {
                    row = account;
                    break;
                }
            saveLines(roleFile, rows);
        }
        refreshAll();
        QMessageBox::information(&dialog, "Tài khoản",
                                 "Đã cập nhật thông tin tài khoản.");
        dialog.accept();
    });

    dialog.exec();
}

void MainWindow::approveServiceRequest()
{
    bool ok = false;
    const int id = QInputDialog::getInt(this, "Dịch vụ", "Mã yêu cầu:",
                                        1, 1, 1000000, 1, &ok);
    if (!ok)
        return;
    QList<QStringList> rows = readPipeFile("rentals.txt");
    for (QStringList &row : rows)
        if (!row.isEmpty() && row[0] == QString::number(id) && row.size() >= 9) {
            row[8] = "1";
            saveLines("rentals.txt", rows);
            refreshAll();
            QMessageBox::information(this, "Dịch vụ", "Đã duyệt yêu cầu.");
            return;
        }
    QMessageBox::warning(this, "Dịch vụ", "Không tìm thấy yêu cầu.");
}

void MainWindow::rejectServiceRequest()
{
    bool ok = false;
    const int id = QInputDialog::getInt(this, "Dịch vụ", "Mã yêu cầu:",
                                        1, 1, 1000000, 1, &ok);
    if (!ok)
        return;
    QList<QStringList> rows = readPipeFile("rentals.txt");
    for (QStringList &row : rows)
        if (!row.isEmpty() && row[0] == QString::number(id) && row.size() >= 9) {
            row[8] = "2";
            saveLines("rentals.txt", rows);
            refreshAll();
            QMessageBox::information(this, "Dịch vụ", "Đã từ chối yêu cầu.");
            return;
        }
    QMessageBox::warning(this, "Dịch vụ", "Không tìm thấy yêu cầu.");
}

void MainWindow::completeServiceRequest()
{
    if (currentEmployee.isEmpty()) {
        QMessageBox::information(this, "Dịch vụ",
                                 "Hãy đăng nhập tài khoản nhân viên trước.");
        return;
    }
    const int row = selectedRow(employeeServiceTable);
    if (row < 0)
        return;
    const QString id = employeeServiceTable->item(row, 0)->text();
    QList<QStringList> requests = readPipeFile("rentals.txt");
    for (QStringList &request : requests) {
        if (request.isEmpty() || request[0] != id || request.size() < 9)
            continue;
        if (request[8] != "1") {
            QMessageBox::warning(this, "Dịch vụ",
                                 "Chỉ xác nhận hoàn thành yêu cầu đã được duyệt.");
            return;
        }
        if (QMessageBox::question(this, "Hoàn thành dịch vụ",
                                  "Xác nhận đã hoàn thành yêu cầu dịch vụ này?")
            != QMessageBox::Yes)
            return;
        request[8] = "4";
        saveLines("rentals.txt", requests);
        refreshAll();
        QMessageBox::information(this, "Dịch vụ",
                                 "Đã xác nhận hoàn thành yêu cầu #" + id + ".");
        return;
    }
    QMessageBox::warning(this, "Dịch vụ", "Không tìm thấy yêu cầu.");
}

void MainWindow::addHotel()
{
    bool ok = false;
    const QString id = QInputDialog::getText(this, "Thêm khách sạn", "Mã khách sạn:", QLineEdit::Normal, "", &ok);
    if (!ok || id.trimmed().isEmpty()) return;
    const QString name = QInputDialog::getText(this, "Thêm khách sạn", "Tên khách sạn:", QLineEdit::Normal, "", &ok);
    if (!ok || name.trimmed().isEmpty()) return;
    const QString address = QInputDialog::getText(this, "Thêm khách sạn", "Địa chỉ:", QLineEdit::Normal, "", &ok);
    if (!ok) return;
    if (id.contains('|') || name.contains('|') || address.contains('|')) {
        QMessageBox::warning(this, "Dữ liệu không hợp lệ", "Thông tin không được chứa ký tự |.");
        return;
    }

    QList<QStringList> rows = readPipeFile("hotels.txt");
    for (const QStringList &row : rows)
        if (!row.isEmpty() && row[0] == id.trimmed()) {
            QMessageBox::warning(this, "Trùng dữ liệu", "Mã khách sạn đã tồn tại.");
            return;
        }
    const QString imagePath = chooseAndStoreImage(
        this, "Chọn ảnh khách sạn", "hotel_" + id.trimmed());
    if (imagePath.contains('|')) {
        QMessageBox::warning(this, "Dữ liệu không hợp lệ", "Đường dẫn ảnh không hợp lệ.");
        return;
    }
    rows.append({id.trimmed(), name.trimmed(), address.trimmed(), imagePath});
    saveLines("hotels.txt", rows);
    refreshAll();
}

void MainWindow::addRoom()
{
    bool ok = false;
    const QString numberText = QInputDialog::getText(this, "Thêm phòng", "Số phòng:", QLineEdit::Normal, "", &ok);
    if (!ok || numberText.trimmed().isEmpty()) return;
    const QString hotelId = QInputDialog::getText(this, "Thêm phòng", "Mã khách sạn:", QLineEdit::Normal, "", &ok);
    if (!ok || hotelId.trimmed().isEmpty()) return;
    const QString type = QInputDialog::getText(this, "Thêm phòng", "Loại phòng:", QLineEdit::Normal, "", &ok);
    if (!ok || type.trimmed().isEmpty()) return;
    const QString price = QInputDialog::getText(this, "Thêm phòng", "Giá mỗi đêm:", QLineEdit::Normal, "", &ok);
    if (!ok || price.trimmed().isEmpty()) return;

    bool priceOk = false;
    const double priceValue = price.toDouble(&priceOk);
    bool roomNumberOk = false;
    numberText.toInt(&roomNumberOk);
    bool hotelExists = false;
    for (const QStringList &hotel : readPipeFile("hotels.txt"))
        if (!hotel.isEmpty() && hotel[0] == hotelId.trimmed()) hotelExists = true;
    if (!hotelExists || !roomNumberOk || !priceOk || priceValue <= 0 ||
        numberText.contains('|') || hotelId.contains('|') || type.contains('|')) {
        QMessageBox::warning(this, "Dữ liệu không hợp lệ",
                             "Khách sạn phải tồn tại, giá phải dương và thông tin không được chứa |.");
        return;
    }
    QList<QStringList> rows = readPipeFile("rooms.txt");
    for (const QStringList &room : rows)
        if (room.size() >= 2 && room[0] == numberText.trimmed() &&
            room[1] == hotelId.trimmed()) {
            QMessageBox::warning(this, "Trùng dữ liệu", "Số phòng đã tồn tại tại khách sạn này.");
            return;
        }
    const QString imagePath = chooseAndStoreImage(
        this, "Chọn ảnh phòng",
        "room_" + hotelId.trimmed() + "_" + numberText.trimmed());
    if (imagePath.contains('|')) {
        QMessageBox::warning(this, "Dữ liệu không hợp lệ", "Đường dẫn ảnh không hợp lệ.");
        return;
    }
    rows.append({numberText.trimmed(), hotelId.trimmed(), type.trimmed(),
                 QString::number(priceValue, 'g', 15), "1", imagePath});
    saveLines("rooms.txt", rows);
    refreshAll();
}

void MainWindow::addCustomer()
{
    bool ok = false;
    const QString username = QInputDialog::getText(this, "Thêm khách hàng", "Tài khoản:", QLineEdit::Normal, "", &ok);
    if (!ok || username.trimmed().isEmpty()) return;
    const QString password = QInputDialog::getText(this, "Thêm khách hàng", "Mật khẩu:", QLineEdit::Normal, "", &ok);
    if (!ok || password.trimmed().isEmpty()) return;
    const QString name = QInputDialog::getText(this, "Thêm khách hàng", "Họ tên:", QLineEdit::Normal, "", &ok);
    if (!ok || name.trimmed().isEmpty()) return;
    const QString phone = QInputDialog::getText(this, "Thêm khách hàng", "Số điện thoại:", QLineEdit::Normal, "", &ok);
    if (!ok) return;

    QList<QStringList> rows = readPipeFile("customers.txt");
    for (const QStringList &row : rows)
        if (!row.isEmpty() && row[0] == username.trimmed()) {
            QMessageBox::warning(this, "Trùng dữ liệu", "Tài khoản đã tồn tại.");
            return;
        }
    for (const QStringList &employee : readPipeFile("employees.txt"))
        if (!employee.isEmpty() && employee[0] == username.trimmed()) {
            QMessageBox::warning(this, "Trùng dữ liệu",
                                 "Tài khoản đã được nhân viên sử dụng.");
            return;
        }
    if (username.contains('|') || password.contains('|') ||
        name.contains('|') || phone.contains('|')) {
        QMessageBox::warning(this, "Dữ liệu không hợp lệ", "Thông tin không được chứa ký tự |.");
        return;
    }
    rows.append({username.trimmed(), password.trimmed(), name.trimmed(), phone.trimmed()});
    saveLines("customers.txt", rows);
    refreshAll();
}

void MainWindow::addBooking()
{
    bool ok = false;
    const QString username = QInputDialog::getText(
        this, "Đặt phòng", "Tài khoản khách hàng:",
        QLineEdit::Normal, "", &ok);
    if (!ok || username.trimmed().isEmpty())
        return;

    bool customerExists = false;
    for (const QStringList &row : readPipeFile("customers.txt")) {
        if (!row.isEmpty() && row[0] == username.trimmed()) {
            customerExists = true;
            break;
        }
    }
    if (!customerExists) {
        QMessageBox::warning(this, "Không hợp lệ", "Tài khoản khách hàng không tồn tại.");
        return;
    }

    const QString hotelId = QInputDialog::getText(
        this, "Đặt phòng", "Mã khách sạn:",
        QLineEdit::Normal, "", &ok);
    if (!ok || hotelId.trimmed().isEmpty())
        return;

    const QString roomNumber = QInputDialog::getText(
        this, "Đặt phòng", "Số phòng:",
        QLineEdit::Normal, "", &ok);
    if (!ok || roomNumber.trimmed().isEmpty())
        return;

    const int nights = QInputDialog::getInt(
        this, "Đặt phòng", "Số đêm:", 1, 1, 365, 1, &ok);
    if (!ok)
        return;

    const QString arrivalDate = QInputDialog::getText(
        this, "Đặt phòng", "Ngày nhận phòng (dd/MM/yyyy):",
        QLineEdit::Normal, QDate::currentDate().toString("dd/MM/yyyy"), &ok);
    if (!ok || arrivalDate.trimmed().isEmpty())
        return;
    const QDate parsedArrival = QDate::fromString(arrivalDate.trimmed(), "dd/MM/yyyy");
    if (!parsedArrival.isValid() ||
        parsedArrival.toString("dd/MM/yyyy") != arrivalDate.trimmed() ||
        parsedArrival <= QDate::currentDate()) {
        QMessageBox::warning(this, "Không hợp lệ",
                             "Ngày nhận phòng phải là ngày hợp lệ trong tương lai (dd/MM/yyyy).");
        return;
    }
    const QString arrivalTime = QInputDialog::getText(
        this, "Đặt phòng", "Giờ nhận phòng dự kiến (HH:mm):",
        QLineEdit::Normal, "14:00", &ok).trimmed();
    if (!ok)
        return;
    const QTime parsedArrivalTime = QTime::fromString(arrivalTime, "HH:mm");
    if (!parsedArrivalTime.isValid() ||
        parsedArrivalTime.toString("HH:mm") != arrivalTime) {
        QMessageBox::warning(this, "Không hợp lệ",
                             "Giờ nhận phòng phải theo định dạng 24 giờ HH:mm.");
        return;
    }
    bool hotelExists = false;
    for (const QStringList &hotel : readPipeFile("hotels.txt"))
        if (!hotel.isEmpty() && hotel[0] == hotelId.trimmed()) hotelExists = true;
    if (!hotelExists || username.contains('|') || hotelId.contains('|') ||
        roomNumber.contains('|')) {
        QMessageBox::warning(this, "Không hợp lệ", "Khách sạn hoặc thông tin booking không hợp lệ.");
        return;
    }

    QList<QStringList> rooms = readPipeFile("rooms.txt");
    int roomIndex = -1;
    double price = 0;
    for (int i = 0; i < rooms.size(); ++i) {
        QStringList &room = rooms[i];
        if (room.size() >= 5 &&
            room[0] == roomNumber.trimmed() &&
            room[1] == hotelId.trimmed()) {
            roomIndex = i;
            price = room[3].toDouble();
            break;
        }
    }
    if (roomIndex < 0) {
        QMessageBox::warning(this, "Không hợp lệ", "Không tìm thấy phòng trong khách sạn này.");
        return;
    }
    if (rooms[roomIndex][4] != "1") {
        QMessageBox::warning(this, "Phòng đã được đặt", "Phòng này hiện không còn trống.");
        return;
    }

    QList<QStringList> bookings = readPipeFile("bookings.txt");
    int nextId = 1;
    for (const QStringList &row : bookings) {
        if (!row.isEmpty())
            nextId = qMax(nextId, row[0].toInt() + 1);
    }

    const qint64 bookedAt = QDateTime::currentSecsSinceEpoch();
    if (price <= 0) {
        QMessageBox::warning(this, "Lỗi dữ liệu", "Giá phòng không hợp lệ.");
        return;
    }
    const double total = price * nights;
    bookings.append({
        QString::number(nextId),
        username.trimmed(),
        hotelId.trimmed(),
        roomNumber.trimmed(),
        QString::number(nights),
        QString::number(total, 'f', 0),
        "1",
        "0",
        QString::number(bookedAt),
        "0",
        arrivalDate.trimmed(),
        rooms[roomIndex][2],
        "0",
        "0",
        arrivalTime
    });

    rooms[roomIndex][4] = "0";
    saveLines("rooms.txt", rooms);
    saveLines("bookings.txt", bookings);
    refreshAll();

    QMessageBox::information(
        this, "Đặt phòng thành công",
        QString("Đã tạo booking #%1 cho tài khoản %2.")
            .arg(nextId)
            .arg(username.trimmed()));
}

void MainWindow::editHotel()
{
    const int row = selectedRow(hotelTable);
    if (row < 0) return;
    const QString id = hotelTable->item(row, 0)->text();
    QList<QStringList> hotels = readPipeFile("hotels.txt");
    for (QStringList &hotel : hotels) {
    if (hotel.size() < 3 || hotel[0] != id) continue;
    bool ok = false;
    const QString name = QInputDialog::getText(this, "Sửa khách sạn", "Tên:",
                                                QLineEdit::Normal, hotel[1], &ok);
    if (!ok) return;
    const QString address = QInputDialog::getText(this, "Sửa khách sạn", "Địa chỉ:",
                                                   QLineEdit::Normal, hotel[2], &ok);
    if (!ok) return;
    if (name.trimmed().isEmpty() || address.contains('|')) {
        QMessageBox::warning(this, "Dữ liệu không hợp lệ", "Tên/địa chỉ không hợp lệ.");
        return;
    }
    hotel[1] = name.trimmed();
    hotel[2] = address.trimmed();
    if (QMessageBox::question(this, "Ảnh khách sạn",
                              "Bạn có muốn thay đổi ảnh khách sạn?",
                              QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {
        const QString imagePath = chooseAndStoreImage(
            this, "Chọn ảnh khách sạn", "hotel_" + hotel[0]);
        if (!imagePath.isEmpty()) {
            if (hotel.size() < 4)
                hotel.append(imagePath);
            else
                hotel[3] = imagePath;
        }
    }
    saveLines("hotels.txt", hotels);
    refreshAll();
    return;
    }
}

void MainWindow::deleteHotel()
{
    const int row = selectedRow(hotelTable);
    if (row < 0) return;
    const QString id = hotelTable->item(row, 0)->text();
    const auto rooms = readPipeFile("rooms.txt");
    const auto bookings = readPipeFile("bookings.txt");
    const auto reviews = readPipeFile("reviews.txt");
    auto referencesHotel = [&id](const QList<QStringList> &records, int column) {
    for (const QStringList &record : records)
        if (record.size() > column && record[column] == id) return true;
    return false;
    };
    if (referencesHotel(rooms, 1) || referencesHotel(bookings, 2) ||
    referencesHotel(reviews, 1)) {
    QMessageBox::warning(this, "Không thể xóa",
                         "Khách sạn còn phòng, booking hoặc đánh giá liên quan.");
    return;
    }
    if (QMessageBox::question(this, "Xóa khách sạn", "Xác nhận xóa khách sạn này?")
    != QMessageBox::Yes) return;
    QList<QStringList> hotels = readPipeFile("hotels.txt");
    for (int i = hotels.size() - 1; i >= 0; --i)
    if (!hotels[i].isEmpty() && hotels[i][0] == id) hotels.removeAt(i);
    saveLines("hotels.txt", hotels);
    refreshAll();
}

void MainWindow::editRoom()
{
    const int row = selectedRow(roomTable);
    if (row < 0) return;
    const QString number = roomTable->item(row, 0)->text();
    const QString hotelId = roomTable->item(row, 1)->text();
    QList<QStringList> rooms = readPipeFile("rooms.txt");
    const int index = findRoomRow(rooms, hotelId, number);
    if (index < 0) return;
    bool ok = false;
    const QString newNumberText = QInputDialog::getText(
        this, "Sửa phòng", "Số phòng:", QLineEdit::Normal, number, &ok);
    if (!ok) return;
    const QString newNumber = newNumberText.trimmed();
    bool newNumberIsInt = false;
    const int parsedNewNumber = newNumber.toInt(&newNumberIsInt);
    if (!newNumberIsInt || parsedNewNumber <= 0) {
        QMessageBox::warning(this, "Dữ liệu không hợp lệ", "Số phòng không hợp lệ.");
        return;
    }
    for (int i = 0; i < rooms.size(); ++i) {
        if (i != index && rooms[i].size() >= 2 &&
            rooms[i][0] == newNumber && rooms[i][1] == hotelId) {
            QMessageBox::warning(this, "Trùng số phòng",
                                 "Số phòng này đã tồn tại trong khách sạn.");
            return;
        }
    }
    const QString type = QInputDialog::getText(this, "Sửa phòng", "Loại phòng:",
                                            QLineEdit::Normal, rooms[index][2], &ok);
    if (!ok) return;
    const double price = QInputDialog::getDouble(this, "Sửa phòng", "Giá mỗi đêm:",
                                              rooms[index][3].toDouble(), 0.01,
                                              1000000000, 2, &ok);
    if (!ok) return;
    if (type.trimmed().isEmpty() || type.contains('|')) {
    QMessageBox::warning(this, "Dữ liệu không hợp lệ", "Loại phòng không hợp lệ.");
    return;
    }
    rooms[index][0] = newNumber;
    rooms[index][2] = type.trimmed();
    rooms[index][3] = QString::number(price, 'f', 2);
    if (QMessageBox::question(this, "Ảnh phòng",
                              "Bạn có muốn thay đổi ảnh phòng?",
                              QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {
        const QString imagePath = chooseAndStoreImage(
            this, "Chọn ảnh phòng",
            "room_" + hotelId + "_" + newNumber);
        if (!imagePath.isEmpty()) {
            if (rooms[index].size() < 6)
                rooms[index].append(imagePath);
            else
                rooms[index][5] = imagePath;
        }
    }
    saveLines("rooms.txt", rooms);
    if (newNumber != number) {
        QList<QStringList> bookings = readPipeFile("bookings.txt");
        bool bookingsChanged = false;
        for (QStringList &booking : bookings)
            if (booking.size() > 3 && booking[2] == hotelId && booking[3] == number) {
                booking[3] = newNumber;
                bookingsChanged = true;
            }
        if (bookingsChanged) saveLines("bookings.txt", bookings);

        QList<QStringList> reviews = readPipeFile("reviews.txt");
        bool reviewsChanged = false;
        for (QStringList &review : reviews)
            if (review.size() > 3 && review[1] == hotelId && review[2] == number) {
                review[2] = newNumber;
                reviewsChanged = true;
            }
        if (reviewsChanged) saveLines("reviews.txt", reviews);
    }
    refreshAll();
}

void MainWindow::deleteRoom()
{
    const int row = selectedRow(roomTable);
    if (row < 0) return;
    const QString number = roomTable->item(row, 0)->text();
    const QString hotelId = roomTable->item(row, 1)->text();
    const auto bookings = readPipeFile("bookings.txt");
    const auto reviews = readPipeFile("reviews.txt");
    auto referencesRoom = [&hotelId, &number](const QList<QStringList> &records,
                                           int hotelColumn, int roomColumn) {
    for (const QStringList &record : records)
        if (record.size() > roomColumn && record[hotelColumn] == hotelId &&
            record[roomColumn] == number) return true;
    return false;
    };
    if (referencesRoom(bookings, 2, 3) || referencesRoom(reviews, 1, 2)) {
    QMessageBox::warning(this, "Không thể xóa",
                         "Phòng đã được tham chiếu bởi booking hoặc đánh giá.");
    return;
    }
    if (QMessageBox::question(this, "Xóa phòng", "Xác nhận xóa phòng này?")
    != QMessageBox::Yes) return;
    QList<QStringList> rooms = readPipeFile("rooms.txt");
    for (int i = rooms.size() - 1; i >= 0; --i)
    if (rooms[i].size() >= 2 && rooms[i][0] == number && rooms[i][1] == hotelId)
        rooms.removeAt(i);
    saveLines("rooms.txt", rooms);
    refreshAll();
}

void MainWindow::editCustomer()
{
    const int row = selectedRow(customerTable);
    if (row < 0) return;
    const QString username = customerTable->item(row, 0)->text();
    QList<QStringList> customers = readPipeFile("customers.txt");
    for (QStringList &customer : customers) {
    if (customer.size() < 4 || customer[0] != username) continue;
    bool ok = false;
    const QString password = QInputDialog::getText(this, "Sửa khách hàng", "Mật khẩu mới:",
                                                    QLineEdit::Password, "", &ok);
    if (!ok) return;
    const QString name = QInputDialog::getText(this, "Sửa khách hàng", "Họ tên:",
                                                QLineEdit::Normal, customer[2], &ok);
    if (!ok) return;
    const QString phone = QInputDialog::getText(this, "Sửa khách hàng", "Số điện thoại:",
                                                 QLineEdit::Normal, customer[3], &ok);
    if (!ok) return;
    if (password.isEmpty() || name.trimmed().isEmpty() ||
        name.contains('|') || phone.contains('|')) {
        QMessageBox::warning(this, "Dữ liệu không hợp lệ", "Thông tin khách hàng không hợp lệ.");
        return;
    }
    customer[1] = password;
    customer[2] = name.trimmed();
    customer[3] = phone.trimmed();
    saveLines("customers.txt", customers);
    refreshAll();
    return;
    }
}

void MainWindow::deleteCustomer()
{
    const int row = selectedRow(customerTable);
    if (row < 0) return;
    const QString username = customerTable->item(row, 0)->text();
    auto referencesCustomer = [&username](const QString &file, int column) {
    for (const QStringList &record : readPipeFile(file))
        if (record.size() > column && record[column] == username) return true;
    return false;
    };
    if (referencesCustomer("bookings.txt", 1) ||
        referencesCustomer("reviews.txt", 0) ||
        referencesCustomer("rentals.txt", 3) ||
        referencesCustomer("support_chats.txt", 0)) {
    QMessageBox::warning(this, "Không thể xóa",
                         "Khách hàng còn booking, dịch vụ, đánh giá hoặc cuộc trò chuyện liên quan.");
    return;
    }
    if (QMessageBox::question(this, "Xóa khách hàng", "Xác nhận xóa tài khoản này?")
    != QMessageBox::Yes) return;
    QList<QStringList> customers = readPipeFile("customers.txt");
    for (int i = customers.size() - 1; i >= 0; --i)
    if (!customers[i].isEmpty() && customers[i][0] == username)
        customers.removeAt(i);
    saveLines("customers.txt", customers);
    if (currentCustomer == username) {
        currentCustomer.clear();
        loginPasswordEdit->clear();
    }
    refreshAll();
}

void MainWindow::editBooking()
{
    const int row = selectedRow(bookingTable);
    if (row < 0) return;
    const QString id = bookingTable->item(row, 0)->text();
    QList<QStringList> bookings = readPipeFile("bookings.txt");
    for (QStringList &booking : bookings) {
        if (booking.size() < 8 || booking[0] != id) continue;
        normalizeBooking(booking);
        if (booking[6] != "1" || booking[7] == "1") {
            QMessageBox::warning(this, "Không thể sửa",
                                 "Chỉ sửa được booking còn hiệu lực và chưa check-in.");
            return;
        }
        const auto rooms = readPipeFile("rooms.txt");
        double nightlyPrice = 0;
        const int roomIndex = booking[3] == "0"
                                  ? -1 : findRoomRow(rooms, booking[2], booking[3]);
        if (roomIndex >= 0) {
            nightlyPrice = rooms[roomIndex][3].toDouble();
        } else if (booking[3] == "0" && !booking[11].isEmpty()) {
            for (const QStringList &room : rooms) {
                if (room.size() < 5 || room[1] != booking[2] ||
                    room[2] != booking[11])
                    continue;
                bool priceOk = false;
                const double candidatePrice = room[3].toDouble(&priceOk);
                if (priceOk && candidatePrice > 0 &&
                    (nightlyPrice == 0 || candidatePrice < nightlyPrice))
                    nightlyPrice = candidatePrice;
            }
        }
        if (nightlyPrice <= 0) {
            QMessageBox::warning(this, "Lỗi dữ liệu", "Không tìm thấy phòng của booking.");
            return;
        }
        bool ok = false;
        const int nights = QInputDialog::getInt(this, "Sửa booking", "Số đêm:",
                                                booking[4].toInt(), 1, 365, 1, &ok);
        if (!ok) return;
        booking[4] = QString::number(nights);
        booking[5] = QString::number(nightlyPrice * nights, 'f', 0);
        saveLines("bookings.txt", bookings);
        refreshAll();
        return;
    }
}

void MainWindow::cancelBooking()
{
    const int row = selectedRow(bookingTable);
    if (row < 0) return;
    const QString id = bookingTable->item(row, 0)->text();
    QList<QStringList> bookings = readPipeFile("bookings.txt");
    int bookingIndex = -1;
    for (int i = 0; i < bookings.size(); ++i)
        if (bookings[i].size() >= 8 && bookings[i][0] == id) {
            bookingIndex = i;
            break;
        }
    if (bookingIndex < 0) return;
    normalizeBooking(bookings[bookingIndex]);
    QStringList &booking = bookings[bookingIndex];
    if (booking[6] != "1" || booking[7] == "1") {
        QMessageBox::warning(this, "Không thể hủy",
                             "Booking đã hủy hoặc đã check-in.");
        return;
    }
    if (QMessageBox::question(this, "Hủy booking", "Xác nhận hủy booking này?")
        != QMessageBox::Yes) return;
    booking[6] = "0";
    QList<QStringList> rooms = readPipeFile("rooms.txt");
    const int roomIndex = findRoomRow(rooms, booking[2], booking[3]);
    if (roomIndex >= 0) rooms[roomIndex][4] = "1";
    saveLines("bookings.txt", bookings);
    saveLines("rooms.txt", rooms);
    refreshAll();
}

void MainWindow::deleteBooking()
{
    const int row = selectedRow(bookingTable);
    if (row < 0) return;
    const QString id = bookingTable->item(row, 0)->text();
    QList<QStringList> bookings = readPipeFile("bookings.txt");
    int bookingIndex = -1;
    for (int i = 0; i < bookings.size(); ++i)
        if (bookings[i].size() >= 8 && bookings[i][0] == id) {
            bookingIndex = i;
            break;
        }
    if (bookingIndex < 0) return;
    normalizeBooking(bookings[bookingIndex]);
    const QStringList booking = bookings[bookingIndex];
    if (booking[7] == "1") {
        QMessageBox::warning(this, "Không thể xóa", "Không thể xóa booking đã check-in.");
        return;
    }
    if (QMessageBox::question(this, "Xóa booking", "Xác nhận xóa booking này?")
        != QMessageBox::Yes) return;
    QList<QStringList> rooms = readPipeFile("rooms.txt");
    const int roomIndex = findRoomRow(rooms, booking[2], booking[3]);
    if (booking[6] == "1" && roomIndex >= 0) rooms[roomIndex][4] = "1";
    bookings.removeAt(bookingIndex);
    saveLines("bookings.txt", bookings);
    saveLines("rooms.txt", rooms);
    refreshAll();
}

void MainWindow::checkInBooking()
{
    if (currentEmployee.isEmpty()) {
        QMessageBox::information(this, "Nhân viên", "Hãy đăng nhập tài khoản nhân viên trước.");
        return;
    }
    const int row = selectedRow(employeeBookingTable);
    if (row < 0) return;
    const QString id = employeeBookingTable->item(row, 0)->text();
    QList<QStringList> bookings = readPipeFile("bookings.txt");
    for (QStringList &booking : bookings) {
        if (booking.size() < 8 || booking[0] != id) continue;
        normalizeBooking(booking);
        if (booking[6] != "1" || booking[7] == "1" ||
            booking[12] == "1" || booking[3] == "0") {
            QMessageBox::warning(this, "Không hợp lệ",
                                 "Booking phải còn hiệu lực, đã có phòng và chưa check-in.");
            return;
        }
        booking[7] = "1";
        booking[9] = QString::number(QDateTime::currentSecsSinceEpoch());
        saveLines("bookings.txt", bookings);
        refreshAll();
        QMessageBox::information(this, "Check-in", "Đã xác nhận check-in.");
        return;
    }
    QMessageBox::warning(this, "Không tìm thấy", "Không tìm thấy booking.");
}

void MainWindow::checkOutBooking()
{
    if (currentEmployee.isEmpty()) {
        QMessageBox::information(this, "Nhân viên", "Hãy đăng nhập tài khoản nhân viên trước.");
        return;
    }
    const int row = selectedRow(employeeBookingTable);
    if (row < 0) return;
    const QString id = employeeBookingTable->item(row, 0)->text();
    QList<QStringList> bookings = readPipeFile("bookings.txt");
    for (QStringList &booking : bookings) {
        if (booking.size() < 8 || booking[0] != id)
            continue;
        normalizeBooking(booking);
        if (booking[6] != "1" || booking[7] != "1" || booking[12] == "1") {
            QMessageBox::warning(this, "Check-out",
                                 "Chỉ check-out booking đang lưu trú và đã check-in.");
            return;
        }
        QList<QStringList> rooms = readPipeFile("rooms.txt");
        const int actualRoomIndex = findRoomRow(rooms, booking[2], booking[3]);
        if (actualRoomIndex < 0) {
            QMessageBox::warning(this, "Lỗi dữ liệu", "Không tìm thấy phòng của booking.");
            return;
        }
        booking[6] = "0";
        booking[12] = "1";
        booking[13] = QString::number(QDateTime::currentSecsSinceEpoch());
        rooms[actualRoomIndex][4] = "1";
        saveLines("bookings.txt", bookings);
        saveLines("rooms.txt", rooms);
        refreshAll();
        if (!exportInvoiceForBooking(id)) {
            QMessageBox::warning(this, "Check-out",
                                 "Đã check-out và trả phòng, nhưng không thể ghi hóa đơn.");
            return;
        }
        QMessageBox::information(this, "Check-out",
                                 "Đã ghi nhận doanh thu, trả phòng và xuất hóa đơn.");
        return;
    }
    QMessageBox::warning(this, "Không tìm thấy", "Không tìm thấy booking.");
}

void MainWindow::exportInvoice()
{
    if (currentEmployee.isEmpty()) {
        QMessageBox::information(this, "Nhân viên", "Hãy đăng nhập tài khoản nhân viên trước.");
        return;
    }
    const int row = selectedRow(employeeBookingTable);
    if (row < 0) return;
    const QString id = employeeBookingTable->item(row, 0)->text();
    if (!exportInvoiceForBooking(id))
        QMessageBox::warning(this, "Không thể xuất",
                             "Chỉ xuất hóa đơn cho booking đã check-in và có đủ thông tin.");
    else
        QMessageBox::information(this, "Hóa đơn", "Đã xuất: invoice_" + id + ".txt");
}

bool MainWindow::exportInvoiceForBooking(const QString &id)
{
    const auto bookings = readPipeFile("bookings.txt");
    QStringList booking;
    for (QStringList record : bookings) {
        if (record.size() >= 8 && record[0] == id) {
            normalizeBooking(record);
            booking = record;
            break;
        }
    }
    if (booking.isEmpty() || booking[7] != "1")
        return false;
    QString checkoutAt = "Chưa check-out";
    if (booking[12] == "1") {
        bool checkoutTimeOk = false;
        const qint64 checkoutTimestamp = booking[13].toLongLong(&checkoutTimeOk);
        if (!checkoutTimeOk || checkoutTimestamp <= 0)
            return false;
        checkoutAt = QDateTime::fromSecsSinceEpoch(checkoutTimestamp)
                         .toString("dd/MM/yyyy hh:mm:ss");
    }
    QStringList customer;
    QStringList hotel;
    QStringList room;
    for (const QStringList &record : readPipeFile("customers.txt"))
        if (record.size() >= 4 && record[0] == booking[1]) { customer = record; break; }
    for (const QStringList &record : readPipeFile("hotels.txt"))
        if (record.size() >= 3 && record[0] == booking[2]) { hotel = record; break; }
    for (const QStringList &record : readPipeFile("rooms.txt"))
        if (record.size() >= 5 && record[0] == booking[3] && record[1] == booking[2]) {
            room = record;
            break;
        }
    if (customer.isEmpty() || hotel.isEmpty() || room.isEmpty()) {
        return false;
    }
    const QString exportedAt = QDateTime::currentDateTime()
                                   .toString("dd/MM/yyyy hh:mm:ss");
    const QString bookedAt = QDateTime::fromSecsSinceEpoch(booking[8].toLongLong())
                                 .toString("dd/MM/yyyy hh:mm:ss");
    const QString checkedInAt = QDateTime::fromSecsSinceEpoch(booking[9].toLongLong())
                                    .toString("dd/MM/yyyy hh:mm:ss");
    const QString invoice = QString(
        "============= HOA DON KHACH SAN =============\n"
        "Thoi gian xuat: %1\nMa booking: %2\nKhach hang: %3 (%4)\n"
        "Dien thoai: %5\nMa khach san: %6\nTen khach san: %7\nDia chi: %8\n"
        "Phong: %9 - %10\nGia/dem: %11 VND\nSo dem: %12\nTong tien: %13 VND\n"
        "Thoi gian dat: %14\nThoi gian check-in: %15\n"
        "Thoi gian check-out: %16\n=============================================\n")
        .arg(exportedAt, booking[0], customer[2], customer[0], customer[3],
             hotel[0], hotel[1], hotel[2], room[0], room[2], formatMoney(room[3]),
             booking[4], formatMoney(booking[5]), bookedAt, checkedInAt, checkoutAt);
    const QString fileName = "invoice_" + id + ".txt";
    QFile file(dataFilePath(fileName));
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return false;
    QTextStream stream(&file);
    stream << invoice;
    stream.flush();
    return stream.status() == QTextStream::Ok &&
           file.error() == QFileDevice::NoError;
}

void MainWindow::serveNextCustomer()
{
    if (currentEmployee.isEmpty()) {
        QMessageBox::information(this, "Nhân viên", "Hãy đăng nhập tài khoản nhân viên trước.");
        return;
    }
    QString managedHotelId;
    for (const QStringList &employee : readPipeFile("employees.txt"))
        if (employee.size() >= 5 && employee[0] == currentEmployee) {
            managedHotelId = employee[4];
            break;
        }

    QList<QStringList> queue = readPipeFile("waiting_queue.txt");
    QList<QStringList> visible;
    for (const QStringList &row : queue)
        if (row.size() >= 5 && row[4] == "0" &&
            (managedHotelId.isEmpty() || row[1] == managedHotelId))
            visible.append(row);
    if (visible.isEmpty()) {
        QMessageBox::information(this, "Hàng đợi", "Hiện không có khách đang chờ.");
        return;
    }

    QDialog dialog(this);
    dialog.setWindowTitle("Danh sách khách hàng chờ");
    dialog.resize(820, 620);
    dialog.setStyleSheet("QDialog { background: #061522; }");
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    layout->setContentsMargins(22, 18, 22, 18);
    layout->setSpacing(12);
    QLabel *title = new QLabel("Yêu cầu đang chờ tiếp nhận");
    title->setStyleSheet("font-size: 20px; font-weight: 800;");
    layout->addWidget(title);
    QScrollArea *scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    QWidget *body = new QWidget;
    QVBoxLayout *bodyLayout = new QVBoxLayout(body);
    bodyLayout->setSpacing(10);

    for (const QStringList &row : visible) {
        QString hotelName = row[1];
        for (const QStringList &hotel : readPipeFile("hotels.txt"))
            if (hotel.size() >= 2 && hotel[0] == row[1]) {
                hotelName = hotel[1];
                break;
            }
        QFrame *card = new QFrame;
        card->setStyleSheet(
            "QFrame { background: #0D2235; border: 1px solid #31536B; border-radius: 12px; }");
        QVBoxLayout *cardLayout = new QVBoxLayout(card);
        cardLayout->setContentsMargins(14, 12, 14, 12);
        QLabel *customer = new QLabel("Khách: " + row[0]);
        customer->setStyleSheet("font-size: 14px; font-weight: 800;");
        QLabel *hotel = new QLabel("Khách sạn: " + hotelName);
        hotel->setStyleSheet("color: #F4F8FB;");
        QLabel *request = new QLabel("Yêu cầu: " + row[2]);
        request->setWordWrap(true);
        request->setStyleSheet("font-size: 13px;");
        QPushButton *accept = new QPushButton("Tiếp nhận & Nhắn tin");
        accept->setMinimumHeight(38);
        cardLayout->addWidget(customer);
        cardLayout->addWidget(hotel);
        cardLayout->addWidget(request);
        cardLayout->addWidget(accept, 0, Qt::AlignRight);

        QObject::connect(accept, &QPushButton::clicked, &dialog,
                         [this, &dialog, &queue, row] {
            for (QStringList &item : queue)
                if (item.size() >= 5 && item[0] == row[0] &&
                    item[1] == row[1] && item[2] == row[2])
                    item[4] = "1";
            saveLines("waiting_queue.txt", queue);

            QFile chatFile(dataFilePath("support_chats.txt"));
            if (chatFile.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
                QTextStream stream(&chatFile);
                QString requestText = row[2];
                requestText.replace('\t', ' ');
                stream << row[0] << '\t' << currentEmployee << '\t'
                       << currentEmployee << '\t'
                       << QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss")
                       << "\tYêu cầu hàng đợi: " << requestText
                       << "\t0\n";
            }
            refreshAll();
            dialog.accept();
            employeeChatInbox();
        });
        bodyLayout->addWidget(card);
    }
    bodyLayout->addStretch();
    scroll->setWidget(body);
    layout->addWidget(scroll, 1);
    QPushButton *close = new QPushButton("Đóng");
    close->setObjectName("SecondaryBtn");
    QObject::connect(close, &QPushButton::clicked, &dialog, &QDialog::reject);
    layout->addWidget(close, 0, Qt::AlignRight);
    dialog.exec();
}

void MainWindow::manageEmployees()
{
    if (!currentAdmin) {
        QMessageBox::warning(this, "Phân quyền",
                             "Chức năng này chỉ dành cho quản trị viên.");
        return;
    }

    QDialog dialog(this);
    dialog.setWindowTitle("Quản lý tài khoản nhân viên");
    dialog.resize(880, 560);
    dialog.setStyleSheet("QDialog { background: #061522; }");
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    layout->setContentsMargins(22, 18, 22, 18);
    layout->setSpacing(12);

    QLabel *title = new QLabel("Tài khoản nhân viên");
    title->setStyleSheet("font-size: 20px; font-weight: 800; color: #F4F8FB;");
    QLabel *subtitle = new QLabel("Sửa họ tên, số điện thoại, mật khẩu hoặc xóa tài khoản.");
    subtitle->setStyleSheet("color: #F4F8FB;");
    layout->addWidget(title);
    layout->addWidget(subtitle);

    QTableWidget *table = new QTableWidget;
    table->setColumnCount(5);
    table->setHorizontalHeaderLabels(
        {"Tài khoản", "Họ tên", "Số điện thoại", "Khách sạn phụ trách", "Mật khẩu"});
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setAlternatingRowColors(true);
    table->horizontalHeader()->setStretchLastSection(true);
    table->verticalHeader()->setVisible(false);
    layout->addWidget(table, 1);

    auto reload = [table, this] {
        QList<QStringList> employees = readPipeFile("employees.txt");
        table->setRowCount(employees.size());
        for (int i = 0; i < employees.size(); ++i) {
            const QStringList &e = employees[i];
            QString hotelName = e.value(4);
            for (const QStringList &hotel : readPipeFile("hotels.txt"))
                if (hotel.size() >= 2 && hotel[0] == e.value(4))
                    hotelName = hotel[1];
            table->setItem(i, 0, new QTableWidgetItem(e.value(0)));
            table->setItem(i, 1, new QTableWidgetItem(e.value(2)));
            table->setItem(i, 2, new QTableWidgetItem(e.value(3)));
            table->setItem(i, 3, new QTableWidgetItem(hotelName));
            table->setItem(i, 4, new QTableWidgetItem("••••••"));
        }
    };
    reload();

    QHBoxLayout *buttons = new QHBoxLayout;
    QPushButton *edit = new QPushButton("Sửa tài khoản");
    edit->setObjectName("SecondaryBtn");
    QPushButton *remove = new QPushButton("Xóa tài khoản");
    remove->setObjectName("DangerBtn");
    QPushButton *close = new QPushButton("Đóng");
    close->setObjectName("SecondaryBtn");
    buttons->addWidget(edit);
    buttons->addWidget(remove);
    buttons->addStretch();
    buttons->addWidget(close);
    layout->addLayout(buttons);

    QObject::connect(edit, &QPushButton::clicked, &dialog, [&] {
        const int row = table->currentRow();
        if (row < 0) {
            QMessageBox::information(&dialog, "Chọn nhân viên",
                                     "Hãy chọn một tài khoản nhân viên.");
            return;
        }
        QList<QStringList> employees = readPipeFile("employees.txt");
        if (row >= employees.size())
            return;
        QStringList &employee = employees[row];
        QDialog editDialog(&dialog);
        editDialog.setWindowTitle("Sửa tài khoản nhân viên");
        editDialog.resize(520, 470);
        QVBoxLayout *editRoot = new QVBoxLayout(&editDialog);
        editRoot->setContentsMargins(24, 20, 24, 20);
        editRoot->setSpacing(12);
        QLabel *editTitle = new QLabel("Cập nhật nhân viên");
        editTitle->setStyleSheet("font-size: 18px; font-weight: 800;");
        editRoot->addWidget(editTitle);
        QFrame *editCard = new QFrame;
        editCard->setStyleSheet(
            "QFrame { background: #0D2235; border: 1px solid #31536B; border-radius: 12px; }");
        QFormLayout *editForm = new QFormLayout(editCard);
        editForm->setContentsMargins(18, 16, 18, 16);
        editForm->setSpacing(10);
        QLineEdit *nameEdit = new QLineEdit(employee.value(2));
        QLineEdit *phoneEdit = new QLineEdit(employee.value(3));
        QLineEdit *passwordEdit = new QLineEdit(employee.value(1));
        passwordEdit->setEchoMode(QLineEdit::Password);
        QComboBox *hotelEdit = new QComboBox;
        for (const QStringList &hotel : readPipeFile("hotels.txt"))
            if (hotel.size() >= 2)
                hotelEdit->addItem(hotel[1] + " (" + hotel[0] + ")", hotel[0]);
        int hotelIndex = hotelEdit->findData(employee.value(4));
        if (hotelIndex >= 0)
            hotelEdit->setCurrentIndex(hotelIndex);
        editForm->addRow("Họ tên:", nameEdit);
        editForm->addRow("Số điện thoại:", phoneEdit);
        editForm->addRow("Mật khẩu:", passwordEdit);
        editForm->addRow("Khách sạn phụ trách:", hotelEdit);
        editRoot->addWidget(editCard);
        QHBoxLayout *editButtons = new QHBoxLayout;
        editButtons->addStretch();
        QPushButton *editCancel = new QPushButton("Hủy");
        editCancel->setObjectName("SecondaryBtn");
        QPushButton *editSave = new QPushButton("Lưu thay đổi");
        editButtons->addWidget(editCancel);
        editButtons->addWidget(editSave);
        editRoot->addLayout(editButtons);
        QObject::connect(editCancel, &QPushButton::clicked, &editDialog, &QDialog::reject);
        QObject::connect(editSave, &QPushButton::clicked, &editDialog, [&] {
            const QString name = nameEdit->text().trimmed();
            const QString phone = phoneEdit->text().trimmed();
            const QString password = passwordEdit->text();
            if (name.isEmpty() || phone.contains('|') || name.contains('|') ||
                password.isEmpty() || password.contains('|') ||
                hotelEdit->currentIndex() < 0) {
                QMessageBox::warning(&editDialog, "Dữ liệu không hợp lệ",
                                     "Hãy nhập đầy đủ thông tin hợp lệ.");
                return;
            }
            employee[1] = password;
            employee[2] = name;
            employee[3] = phone;
            employee[4] = hotelEdit->currentData().toString();
            editDialog.accept();
        });
        if (editDialog.exec() != QDialog::Accepted)
            return;
        saveLines("employees.txt", employees);
        reload();
        refreshAll();
        QMessageBox::information(&dialog, "Tài khoản",
                                 "Đã cập nhật tài khoản nhân viên.");
    });

    QObject::connect(remove, &QPushButton::clicked, &dialog, [&] {
        const int row = table->currentRow();
        if (row < 0) {
            QMessageBox::information(&dialog, "Chọn nhân viên",
                                     "Hãy chọn một tài khoản nhân viên.");
            return;
        }
        QList<QStringList> employees = readPipeFile("employees.txt");
        if (row >= employees.size())
            return;
        const QString username = employees[row].value(0);
        if (QMessageBox::question(&dialog, "Xóa nhân viên",
                                  "Xác nhận xóa tài khoản \"" + username + "\"?")
            != QMessageBox::Yes)
            return;

        bool hasReference = false;
        for (const QStringList &chat : readPipeFile("support_chats.txt"))
            if (chat.size() >= 2 && chat[1] == username)
                hasReference = true;
        if (hasReference) {
            QMessageBox::warning(&dialog, "Không thể xóa",
                                 "Nhân viên vẫn còn cuộc trò chuyện liên quan.");
            return;
        }
        employees.removeAt(row);
        saveLines("employees.txt", employees);
        reload();
        refreshAll();
        QMessageBox::information(&dialog, "Tài khoản",
                                 "Đã xóa tài khoản nhân viên.");
    });
    QObject::connect(close, &QPushButton::clicked, &dialog, &QDialog::accept);
    dialog.exec();
}

void MainWindow::registerEmployee()
{
    if (!currentAdmin) {
        QMessageBox::warning(this, "Phân quyền",
                             "Chỉ quản trị viên mới được tạo tài khoản nhân viên.");
        return;
    }
    bool ok = false;
    const QString username = QInputDialog::getText(
        this, "Tạo tài khoản nhân viên", "Tài khoản:", QLineEdit::Normal, "", &ok).trimmed();
    if (!ok || username.isEmpty())
        return;
    const QString password = QInputDialog::getText(
        this, "Tạo tài khoản nhân viên", "Mật khẩu:", QLineEdit::Password, "", &ok);
    if (!ok || password.isEmpty())
        return;
    const QString fullName = QInputDialog::getText(
        this, "Tạo tài khoản nhân viên", "Họ tên:", QLineEdit::Normal, "", &ok).trimmed();
    if (!ok || fullName.isEmpty())
        return;
    const QString phone = QInputDialog::getText(
        this, "Tạo tài khoản nhân viên", "Số điện thoại:", QLineEdit::Normal, "", &ok).trimmed();
    if (!ok)
        return;
    QStringList hotelChoices;
    for (const QStringList &hotel : readPipeFile("hotels.txt"))
        if (hotel.size() >= 2)
            hotelChoices.append(hotel[0] + " | " + hotel[1]);
    if (hotelChoices.isEmpty()) {
        QMessageBox::warning(this, "Tạo tài khoản nhân viên",
                             "Chưa có khach san. Hãy tạo khach san trước.");
        return;
    }
    QString hotelChoice;
    if (!chooseVisibleCard(this, "Tạo tài khoản nhân viên",
                           "Chọn khách sạn phụ trách:",
                           hotelChoices, hotelChoice))
        return;
    const QString hotelId = hotelChoice.section(" | ", 0, 0);
    if (username.contains('|') || password.contains('|') ||
        fullName.contains('|') || phone.contains('|') || username == "admin") {
        QMessageBox::warning(this, "Tài khoản không hợp lệ",
                             "Thông tin không hợp lệ hoặc tài khoản đã được sử dụng.");
        return;
    }
    for (const QStringList &employee : readPipeFile("employees.txt"))
        if (!employee.isEmpty() && employee[0] == username) {
            QMessageBox::warning(this, "Trùng tài khoản", "Tài khoản nhân viên đã tồn tại.");
            return;
        }
    for (const QStringList &customer : readPipeFile("customers.txt"))
        if (!customer.isEmpty() && customer[0] == username) {
            QMessageBox::warning(this, "Trùng tài khoản", "Tài khoản đã được khách hàng sử dụng.");
            return;
        }
    QList<QStringList> employees = readPipeFile("employees.txt");
    employees.append({username, password, fullName, phone, hotelId});
    saveLines("employees.txt", employees);
    QMessageBox::information(this, "Tạo tài khoản", "Đã tạo tài khoản nhân viên.");
}

void MainWindow::loginUnified()
{
    const QString username = loginUsernameEdit->text().trimmed();
    const QString password = loginPasswordEdit->text();
    if (username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "Đăng nhập", "Vui lòng nhập đầy đủ tài khoản và mật khẩu.");
        return;
    }

    int loginRole = 0;
    QString successTitle;
    QStringList adminAccount = readPipeFile("admin.txt").isEmpty()
        ? QStringList({"admin", "123", "Quản trị viên", "0900000000"})
        : readPipeFile("admin.txt").first();
    if (username == "admin" &&
        password == (adminAccount.size() >= 2 ? adminAccount[1] : "123")) {
        loginRole = 1;
        successTitle = "Đăng nhập quản trị thành công.";
    }
    else for (const QStringList &employee : readPipeFile("employees.txt")) {
        if (employee.size() >= 4 && employee[0] == username &&
            employee[0] != "admin" && employee[1] == password) {
            loginRole = 2;
            successTitle = "Đăng nhập nhân viên thành công.";
            break;
        }
    }
    if (loginRole == 0) for (const QStringList &customer : readPipeFile("customers.txt")) {
        if (customer.size() >= 4 && customer[0] == username &&
            customer[1] == password) {
            loginRole = 3;
            successTitle = "Đăng nhập khách hàng thành công.";
            break;
        }
    }

    if (loginRole == 0) {
        QMessageBox::warning(this, "Đăng nhập", "Sai tài khoản hoặc mật khẩu.");
        return;
    }


    QTimer::singleShot(850, this, [this, loginRole, successTitle, username] {
        if (loginRole == 1) {
            currentEmployee = username;
            currentAdmin = true;
            currentCustomer.clear();
        } else if (loginRole == 2) {
            currentEmployee = username;
            currentAdmin = false;
            currentCustomer.clear();
        } else {
            currentCustomer = username;
            currentEmployee.clear();
            currentAdmin = false;
        }
        refreshAll();
        QMessageBox::information(this, "Đăng nhập", successTitle);
    });
}

void MainWindow::loginAdmin()
{
    const QString username = loginUsernameEdit->text().trimmed();
    const QString password = loginPasswordEdit->text();
    QStringList adminAccount = readPipeFile("admin.txt").isEmpty()
        ? QStringList({"admin", "123", "Quản trị viên", "0900000000"})
        : readPipeFile("admin.txt").first();
    if (username == "admin" &&
        password == (adminAccount.size() >= 2 ? adminAccount[1] : "123")) {
        currentEmployee = username;
        currentAdmin = true;
        currentCustomer.clear();
        refreshAll();
        QMessageBox::information(this, "Đăng nhập", "Đăng nhập quản trị thành công.");
        return;
    }
    QMessageBox::warning(this, "Đăng nhập", "Sai tài khoản hoặc mật khẩu quản trị.");
}

void MainWindow::loginEmployee()
{
    const QString username = loginUsernameEdit->text().trimmed();
    const QString password = loginPasswordEdit->text();
    for (const QStringList &employee : readPipeFile("employees.txt")) {
        if (employee.size() >= 4 && employee[0] == username &&
            employee[0] != "admin" && employee[1] == password) {
            currentEmployee = username;
            currentAdmin = false;
            currentCustomer.clear();
            refreshAll();
            QMessageBox::information(this, "Đăng nhập", "Đăng nhập nhân viên thành công.");
            return;
        }
    }
    QMessageBox::warning(this, "Đăng nhập", "Sai tài khoản hoặc mật khẩu nhân viên.");
}

void MainWindow::logoutEmployee()
{
    currentEmployee.clear();
    currentAdmin = false;
    currentCustomer.clear();
    loginPasswordEdit->clear();
    refreshAll();
}

void MainWindow::loginCustomer()
{
    const QString username = loginUsernameEdit->text().trimmed();
    const QString password = loginPasswordEdit->text();
    for (const QStringList &customer : readPipeFile("customers.txt")) {
        if (customer.size() >= 4 && customer[0] == username && customer[1] == password) {
            currentCustomer = username;
            currentEmployee.clear();
            currentAdmin = false;
            refreshAll();
            QMessageBox::information(this, "Đăng nhập", "Đăng nhập khách hàng thành công.");
            return;
        }
    }
    QMessageBox::warning(this, "Đăng nhập", "Sai tài khoản hoặc mật khẩu khách hàng.");
}

void MainWindow::logoutCustomer()
{
    currentCustomer.clear();
    currentEmployee.clear();
    currentAdmin = false;
    loginPasswordEdit->clear();
    refreshAll();
}

void MainWindow::registerCustomer()
{
    const QString username = loginUsernameEdit->text().trimmed();
    const QString password = loginPasswordEdit->text();
    if (username.isEmpty() || password.isEmpty() ||
        username.contains('|') || password.contains('|')) {
        QMessageBox::warning(this, "Đăng ký", "Vui lòng nhập tài khoản và mật khẩu hợp lệ.");
        return;
    }
    QList<QStringList> customers = readPipeFile("customers.txt");
    for (const QStringList &customer : customers)
        if (!customer.isEmpty() && customer[0] == username) {
            QMessageBox::warning(this, "Đăng ký", "Tài khoản đã tồn tại.");
            return;
        }
    for (const QStringList &employee : readPipeFile("employees.txt"))
        if (!employee.isEmpty() && employee[0] == username) {
            QMessageBox::warning(this, "Đăng ký",
                                 "Tài khoản đã được nhân viên sử dụng.");
            return;
        }
    bool ok = false;
    const QString name = QInputDialog::getText(this, "Đăng ký", "Họ tên:",
                                                QLineEdit::Normal, "", &ok);
    if (!ok) return;
    const QString phone = QInputDialog::getText(this, "Đăng ký", "Số điện thoại:",
                                                 QLineEdit::Normal, "", &ok);
    if (!ok) return;
    if (name.trimmed().isEmpty() || name.contains('|') || phone.contains('|')) {
        QMessageBox::warning(this, "Đăng ký", "Thông tin cá nhân không hợp lệ.");
        return;
    }
    customers.append({username, password, name.trimmed(), phone.trimmed()});
    saveLines("customers.txt", customers);
    refreshAll();
    QMessageBox::information(this, "Đăng ký", "Tạo tài khoản thành công. Hãy đăng nhập.");
}

void MainWindow::customerBookRoom()
{
    if (currentCustomer.isEmpty()) {
        QMessageBox::information(this, "Đặt phòng", "Hãy đăng nhập tài khoản khách hàng trước.");
        return;
    }
    if (readPipeFile("hotels.txt").isEmpty()) {
        QMessageBox::information(this, "Đặt phòng", "Chưa có khách sạn.");
        return;
    }
    QString hotelId;
    if (!chooseHotelForBooking(this, hotelId))
        return;

    QList<QStringList> selectedRooms;
    int nights = 1;
    QString arrivalText;
    QString arrivalTime;
    if (!chooseRoomsAndDetailsForBooking(this, hotelId, selectedRooms,
                                         nights, arrivalText, arrivalTime))
        return;
    const int quantity = selectedRooms.size();

    QList<QStringList> bookings = readPipeFile("bookings.txt");
    QList<QStringList> rooms = readPipeFile("rooms.txt");
    int nextId = 1;
    for (const QStringList &booking : bookings)
        if (!booking.isEmpty()) nextId = qMax(nextId, booking[0].toInt() + 1);
    const QString batchId = QString::number(nextId);
    const qint64 bookedAt = QDateTime::currentSecsSinceEpoch();
    for (int i = 0; i < quantity; ++i) {
        const QStringList &room = selectedRooms[i];
        bool priceOk = false;
        const double nightlyPrice = room[3].toDouble(&priceOk);
        if (!priceOk || nightlyPrice <= 0)
            continue;
        const double total = nightlyPrice * nights;
        bookings.append({QString::number(nextId + i), currentCustomer, hotelId, room[0],
                         QString::number(nights), QString::number(total, 'f', 0), "1", "0",
                         QString::number(bookedAt), "0",
                         arrivalText.trimmed(), room[2], "0", "0", arrivalTime, batchId});
        for (QStringList &roomRow : rooms)
            if (roomRow[0] == room[0] && roomRow[1] == hotelId)
                roomRow[4] = "0";
    }
    saveLines("bookings.txt", bookings);
    saveLines("rooms.txt", rooms);
    refreshAll();
    QString selectedNumbers;
    for (int i = 0; i < selectedRooms.size(); ++i) {
        if (i > 0)
            selectedNumbers += ", ";
        selectedNumbers += selectedRooms[i][0];
    }
    QMessageBox::information(this, "Đặt phòng",
                             QString("Đã đặt %1 phòng: %2.")
                                 .arg(quantity).arg(selectedNumbers));
}

void MainWindow::customerCancelBooking()
{
    if (currentCustomer.isEmpty()) {
        QMessageBox::information(this, "Hủy booking", "Hãy đăng nhập trước.");
        return;
    }

    QList<QStringList> bookings = readPipeFile("bookings.txt");
    struct CancelGroup {
        QString batchKey;
        QString firstId;
        QString hotelId;
        QString plannedArrival;
        QStringList rooms;
    };
    QList<CancelGroup> groups;
    for (QStringList &booking : bookings) {
        if (booking.size() < 8 || booking[1] != currentCustomer)
            continue;
        normalizeBooking(booking);
        if (booking[6] != "1" || booking[7] == "1" || booking[12] == "1")
            continue;
        QString batchKey = booking.size() >= 16 ? booking[15].trimmed() : QString();
        if (batchKey.isEmpty())
            batchKey = booking[8] + "|" + booking[2] + "|" +
                       booking[10] + "|" + booking[14];

        int groupIndex = -1;
        for (int i = 0; i < groups.size(); ++i)
            if (groups[i].batchKey == batchKey) {
                groupIndex = i;
                break;
            }
        if (groupIndex < 0) {
            CancelGroup group;
            group.batchKey = batchKey;
            group.firstId = booking[0];
            group.hotelId = booking[2];
            group.plannedArrival = booking[10] +
                (booking[14].isEmpty() ? QString() : " " + booking[14]);
            groups.append(group);
            groupIndex = groups.size() - 1;
        }
        const QString roomText = booking[3] == "0"
            ? "Loại " + booking[11] : "Phòng " + booking[3];
        if (!groups[groupIndex].rooms.contains(roomText))
            groups[groupIndex].rooms.append(roomText);
    }

    if (groups.isEmpty()) {
        QMessageBox::information(this, "Hủy booking",
                                 "Không có booking chưa check-in để hủy.");
        return;
    }

    QDialog dialog(this);
    dialog.setWindowTitle("Chọn booking cần hủy");
    dialog.resize(760, 560);
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    QLabel *title = new QLabel("Chọn booking chưa check-in");
    QFont titleFont = title->font();
    titleFont.setPointSize(18);
    titleFont.setBold(true);
    title->setFont(titleFont);
    layout->addWidget(title);
    QScrollArea *scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    QWidget *list = new QWidget;
    QVBoxLayout *listLayout = new QVBoxLayout(list);
    listLayout->setContentsMargins(10, 10, 10, 10);
    listLayout->setSpacing(10);
    QString targetBatchKey;
    QString displaySelectedId;

    for (const CancelGroup &group : groups) {
        const QString displayId = group.batchKey.contains('|')
            ? group.firstId : group.batchKey;
        QPushButton *card = new QPushButton(
            QString("Mã booking #%1\nKhách sạn: %2\n%3\nNgày nhận: %4")
                .arg(displayId, group.hotelId, group.rooms.join(", "),
                     group.plannedArrival));
        card->setMinimumHeight(96);
        card->setStyleSheet(
            "text-align: left; padding: 12px; background: #0D2235;"
            "border: 1px solid #DCE4F0; border-radius: 10px;");
        QObject::connect(card, &QPushButton::clicked, &dialog,
                         [&dialog, &targetBatchKey, &displaySelectedId, group, displayId] {
            targetBatchKey = group.batchKey;
            displaySelectedId = displayId;
            dialog.accept();
        });
        listLayout->addWidget(card);
    }
    listLayout->addStretch();
    scroll->setWidget(list);
    layout->addWidget(scroll);
    QPushButton *closeButton = new QPushButton("Đóng");
    layout->addWidget(closeButton, 0, Qt::AlignRight);
    QObject::connect(closeButton, &QPushButton::clicked, &dialog, &QDialog::reject);
    if (dialog.exec() != QDialog::Accepted || targetBatchKey.isEmpty())
        return;

    if (QMessageBox::question(this, "Xác nhận hủy booking",
                              "Bạn có xác nhận hủy booking đã chọn không?",
                              QMessageBox::Yes | QMessageBox::No,
                              QMessageBox::No) != QMessageBox::Yes)
        return;

    QList<QStringList> rooms = readPipeFile("rooms.txt");
    int cancelledCount = 0;
    for (QStringList &booking : bookings) {
        if (booking.size() < 8 || booking[1] != currentCustomer)
            continue;
        normalizeBooking(booking);
        QString batchKey = booking.size() >= 16 ? booking[15].trimmed() : QString();
        if (batchKey.isEmpty())
            batchKey = booking[8] + "|" + booking[2] + "|" +
                       booking[10] + "|" + booking[14];
        if (batchKey != targetBatchKey)
            continue;
        if (booking[6] != "1" || booking[7] == "1") {
            QMessageBox::warning(this, "Hủy booking",
                                 "Chỉ hủy được booking còn hiệu lực của bạn, chưa check-in.");
            return;
        }
        booking[6] = "0";
        const int roomIndex = findRoomRow(rooms, booking[2], booking[3]);
        if (roomIndex >= 0) rooms[roomIndex][4] = "1";
        ++cancelledCount;
    }
    if (cancelledCount == 0) {
        QMessageBox::warning(this, "Hủy booking", "Không tìm thấy booking.");
        return;
    }
    saveLines("bookings.txt", bookings);
    saveLines("rooms.txt", rooms);
    refreshAll();
    QMessageBox::information(this, "Hủy booking",
                             QString("Đã hủy %1 phòng trong mã booking #%2.")
                                 .arg(cancelledCount).arg(displaySelectedId));
}

void MainWindow::customerShowHistory()
{
    if (currentCustomer.isEmpty()) {
        QMessageBox::information(this, "Lịch sử", "Hãy đăng nhập trước.");
        return;
    }
    struct HistoryGroup {
        QString batchId;
        QString firstId;
        QString hotelId;
        QString plannedArrival;
        QString nights;
        QString bookedAt;
        double total = 0;
        QStringList rooms;
        QString status;
    };
    QList<HistoryGroup> groups;
    for (QStringList booking : readPipeFile("bookings.txt")) {
        if (booking.size() < 8 || booking[1] != currentCustomer) continue;
        normalizeBooking(booking);
        const QString status = booking[12] == "1" ? "Đã check-out"
                              : booking[6] == "0" ? "Đã hủy"
                              : booking[7] == "1" ? "Đã check-in"
                              : booking[3] == "0" ? "Chưa có phòng" : "Chờ check-in";
        bool timestampOk = false;
        const qint64 timestamp = booking[8].toLongLong(&timestampOk);
        const QString bookedAt = timestampOk && timestamp > 0
            ? QDateTime::fromSecsSinceEpoch(timestamp).toString("dd/MM/yyyy HH:mm:ss")
            : "Không có dữ liệu";
        QString batchId = booking.size() >= 16 ? booking[15].trimmed() : QString();
        if (batchId.isEmpty())
            batchId = QString::number(timestamp) + "|" + booking[2] + "|" +
                      booking[10] + "|" + booking[14];

        int groupIndex = -1;
        for (int i = 0; i < groups.size(); ++i)
            if (groups[i].batchId == batchId) {
                groupIndex = i;
                break;
            }
        if (groupIndex < 0) {
            HistoryGroup group;
            group.batchId = batchId;
            group.firstId = booking[0];
            group.hotelId = booking[2];
            group.plannedArrival = booking[10] +
                (booking[14].isEmpty() ? QString() : " " + booking[14]);
            group.nights = booking[4];
            group.bookedAt = bookedAt;
            group.status = status;
            groups.append(group);
            groupIndex = groups.size() - 1;
        }
        groups[groupIndex].total += booking[5].toDouble();
        const QString room = booking[3] == "0"
            ? "Loại " + booking[11] + " (chờ xếp)"
            : "Phòng " + booking[3];
        if (!groups[groupIndex].rooms.contains(room))
            groups[groupIndex].rooms.append(room);
        if (groups[groupIndex].status != status)
            groups[groupIndex].status = "Có trạng thái khác nhau";
    }
    QStringList history;
    for (const HistoryGroup &group : groups) {
        const QString displayId = group.batchId.contains('|')
            ? group.firstId : group.batchId;
        history.append(QString("#%1 | KS %2 | %3 | Nhận %4 | %5 đêm | %6 VND | Đặt lúc %7 | %8")
                           .arg(displayId, group.hotelId, group.rooms.join(", "),
                                group.plannedArrival, group.nights,
                                formatMoney(QString::number(group.total, 'f', 0)),
                                group.bookedAt, group.status));
    }
    QMessageBox::information(this, "Lịch sử đặt phòng",
                             history.isEmpty() ? "Bạn chưa có booking." : history.join('\n'));
}

void MainWindow::customerAddReview()
{
    if (currentCustomer.isEmpty()) {
        QMessageBox::information(this, "Đánh giá", "Hãy đăng nhập trước.");
        return;
    }
    QStringList eligible;
    for (const QStringList &booking : readPipeFile("bookings.txt"))
        if (booking.size() >= 8 && booking[1] == currentCustomer &&
            booking[7] == "1")
            eligible.append(QString("#%1 | KS %2 | Phòng %3")
                                .arg(booking[0], booking[2], booking[3]));
    if (eligible.isEmpty()) {
        QMessageBox::information(this, "Đánh giá", "Chỉ đánh giá được booking đã check-in.");
        return;
    }
    QString selected;
    if (!chooseVisibleCard(this, "Đánh giá",
                           "Chọn booking cần đánh giá:",
                           eligible, selected))
        return;
    bool ok = false;
    const QString id = selected.section(" | ", 0, 0).mid(1);
    QString ratingChoice;
    if (!chooseVisibleCard(this, "Chọn số sao",
                           "Chạm vào mức đánh giá:",
                           {"★★★★★ - 5 sao", "★★★★☆ - 4 sao",
                            "★★★☆☆ - 3 sao", "★★☆☆☆ - 2 sao",
                            "★☆☆☆☆ - 1 sao"}, ratingChoice))
        return;
    const int rating = ratingChoice.contains("5 sao") ? 5
                     : ratingChoice.contains("4 sao") ? 4
                     : ratingChoice.contains("3 sao") ? 3
                     : ratingChoice.contains("2 sao") ? 2 : 1;
    const QString comment = QInputDialog::getText(this, "Đánh giá", "Nhận xét:",
                                                   QLineEdit::Normal, "", &ok);
    if (!ok) return;
    if (comment.contains('|')) {
        QMessageBox::warning(this, "Đánh giá", "Nhận xét không được chứa ký tự |.");
        return;
    }
    QStringList booking;
    for (const QStringList &record : readPipeFile("bookings.txt"))
        if (record.size() >= 8 && record[0] == id) { booking = record; break; }
    if (booking.isEmpty()) return;
    QList<QStringList> reviews = readPipeFile("reviews.txt");
    reviews.append({currentCustomer, booking[2], booking[3],
                    QString::number(rating), comment.trimmed()});
    saveLines("reviews.txt", reviews);
    refreshAll();
    QMessageBox::information(this, "Đánh giá", "Cảm ơn bạn đã gửi đánh giá.");
}

void MainWindow::customerRestaurantGuide()
{
    if (currentCustomer.isEmpty()) {
        QMessageBox::information(this, "Hôm nay ăn gì?",
                                 "Hãy đăng nhập tài khoản khách hàng.");
        return;
    }

    struct RestaurantItem {
        QString name;
        QString dishes;
        QString address;
        double rating;
        QString category;
        QString placeId;
    };

    QList<RestaurantItem> restaurants;
    for (const QStringList &row : readPipeFile("restaurant_recommendations.txt")) {
        if (row.size() < 4)
            continue;
        bool ok = false;
        const double rating = row[3].toDouble(&ok);
        if (!ok)
            continue;
        restaurants.append({
            row[0].trimmed(),
            row[1].trimmed(),
            row[2].trimmed(),
            rating,
            row.size() >= 5 ? row[4].trimmed() : "Gợi ý",
            ""
        });
    }
    std::sort(restaurants.begin(), restaurants.end(),
              [](const RestaurantItem &a, const RestaurantItem &b) {
                  return a.rating > b.rating;
              });

    QDialog dialog(this);
    dialog.setWindowTitle("Hôm nay ăn gì?");
    dialog.resize(980, 700);
    dialog.setStyleSheet("QDialog { background: #061522; }");
    QVBoxLayout *root = new QVBoxLayout(&dialog);
    root->setContentsMargins(24, 20, 24, 20);
    root->setSpacing(14);

    QLabel *title = new QLabel("Hôm nay ăn gì?");
    title->setStyleSheet("font-size: 22px; font-weight: 800; color: #F4F8FB;");
    QLabel *subtitle = new QLabel(
        "Tìm món yêu thích, xem quán được đánh giá cao và mở đúng vị trí trên Google Maps.");
    subtitle->setStyleSheet("color: #F4F8FB;");
    root->addWidget(title);
    root->addWidget(subtitle);

    QLineEdit *search = new QLineEdit;
    search->setClearButtonEnabled(true);
    search->setPlaceholderText("Tìm món, tên quán hoặc khu vực...");
    search->setMinimumHeight(44);
    search->setStyleSheet(
        "QLineEdit { background: #0D2235; color: #F4F8FB; border: 1px solid #31536B;"
        " border-radius: 10px; padding: 8px 14px; font-size: 14px; }"
        "QLineEdit:focus { border: 2px solid #67E8F9; }");
    QHBoxLayout *searchRow = new QHBoxLayout;
    searchRow->addWidget(search, 1);
    root->addLayout(searchRow);

    QHBoxLayout *quickRow = new QHBoxLayout;
    QLabel *quickLabel = new QLabel("Gợi ý:");
    quickLabel->setStyleSheet("font-weight: 700; color: #F4F8FB;");
    quickRow->addWidget(quickLabel);
    for (const QString word : {"Mì Quảng", "Hải sản", "Bò nướng",
                               "Món Việt", "Bánh xèo", "Món nhẹ"}) {
        QPushButton *chip = new QPushButton(word);
        chip->setCursor(Qt::PointingHandCursor);
        chip->setStyleSheet(
            "QPushButton { background: #0D2235; color: #F4F8FB;"
            " border: 1px solid #31536B; border-radius: 14px; padding: 7px 12px;"
            " font-weight: 600; }"
            "QPushButton:hover { background: #173E63; color: #67E8F9; border-color: #67E8F9; }");
        QObject::connect(chip, &QPushButton::clicked, search, [search, word] {
            search->setText(word);
        });
        quickRow->addWidget(chip);
    }
    quickRow->addStretch();
    root->addLayout(quickRow);

    QScrollArea *scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setStyleSheet("QScrollArea { border: none; background: transparent; }");
    QWidget *body = new QWidget;
    body->setStyleSheet("background: transparent;");
    QVBoxLayout *bodyLayout = new QVBoxLayout(body);
    bodyLayout->setContentsMargins(2, 2, 8, 2);
    bodyLayout->setSpacing(12);
    QList<QFrame *> cards;

    auto refreshCards = [&] {
        while (bodyLayout->count() > 0) {
            QLayoutItem *item = bodyLayout->takeAt(0);
            if (item->widget())
                delete item->widget();
            delete item;
        }
        cards.clear();
        const QString needle = search->text().trimmed().toLower();
        int shown = 0;
        for (const RestaurantItem &item : restaurants) {
            const QString haystack =
                (item.name + " " + item.dishes + " " +
                 item.address + " " + item.category).toLower();
            if (!needle.isEmpty() && !haystack.contains(needle))
                continue;

            QFrame *card = new QFrame;
            card->setMinimumHeight(150);
            card->setStyleSheet(
                "QFrame { background: #0D2235; border: 1px solid #31536B;"
                " border-radius: 14px; }"
                "QFrame:hover { background: #12304A; border: 1px solid #67E8F9; }");
            QHBoxLayout *cardLayout = new QHBoxLayout(card);
            cardLayout->setContentsMargins(16, 14, 16, 14);
            cardLayout->setSpacing(14);

            QLabel *rank = new QLabel(QString::number(++shown));
            rank->setFixedSize(44, 44);
            rank->setAlignment(Qt::AlignCenter);
            rank->setStyleSheet(
                "background: #173E63; color: #67E8F9;"
                "border: 1px solid #67E8F9; border-radius: 22px;"
                "font-size: 16px; font-weight: 800;");

            QVBoxLayout *info = new QVBoxLayout;
            info->setSpacing(4);
            QLabel *name = new QLabel(item.name);
            name->setWordWrap(true);
            name->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
            name->setStyleSheet(
                "font-size: 16px; font-weight: 800; color: #F4F8FB;"
                "border: none; background: transparent;");
            QLabel *dishes = new QLabel("Món gợi ý: " + item.dishes);
            dishes->setWordWrap(true);
            dishes->setStyleSheet(
                "color: #F4F8FB; border: none; background: transparent;");
            QLabel *address = new QLabel("📍 " + item.address);
            address->setWordWrap(true);
            address->setStyleSheet(
                "color: #F4F8FB; border: none; background: transparent;");
            info->addWidget(name);
            info->addWidget(dishes);
            info->addWidget(address);

            QVBoxLayout *actions = new QVBoxLayout;
            actions->setContentsMargins(0, 0, 0, 0);
            actions->setSpacing(4);
            QLabel *rating = new QLabel(
                QString("⭐ %1/5").arg(item.rating, 0, 'f', 1));
            rating->setAlignment(Qt::AlignRight);
            rating->setStyleSheet(
                "color: #D6B36A; font-size: 14px; font-weight: 800;"
                "border: none; background: transparent;");
            QLabel *category = new QLabel(item.category);
            category->setAlignment(Qt::AlignRight);
            category->setWordWrap(true);
            category->setMinimumWidth(150);
            category->setMaximumWidth(220);
            category->setStyleSheet(
                "color: #67E8F9; border: none; background: transparent;");
            QPushButton *mapButton = new QPushButton("Mở Google Maps");
            mapButton->setCursor(Qt::PointingHandCursor);
            mapButton->setMinimumHeight(38);
            mapButton->setMinimumWidth(150);
            mapButton->setStyleSheet(
                "QPushButton { background: #4285F4; color: #F4F8FB;"
                " border: none; border-radius: 8px;"
                " padding: 8px 14px; font-weight: 700; }"
                "QPushButton:hover { background: #3367D6; }");
            QObject::connect(mapButton, &QPushButton::clicked, mapButton,
                             [item] {
                if (!item.placeId.isEmpty()) {
                    QDesktopServices::openUrl(
                        QUrl("https://www.google.com/maps/place/?q=place_id:" +
                             item.placeId));
                    return;
                }
                const QByteArray query =
                    QUrl::toPercentEncoding(item.address + " " + item.name);
                QDesktopServices::openUrl(
                    QUrl("https://www.google.com/maps/search/?api=1&query=" +
                         QString::fromUtf8(query)));
            });
            actions->addWidget(rating);
            actions->addWidget(category);
            actions->addStretch();
            actions->addWidget(mapButton);

            cardLayout->addWidget(rank);
            cardLayout->addLayout(info, 1);
            cardLayout->addLayout(actions);
            bodyLayout->addWidget(card);
            cards.append(card);
        }
        if (shown == 0) {
            QLabel *empty = new QLabel(
                "Không tìm thấy món hoặc quán phù hợp. Hãy thử từ khóa khác.");
            empty->setAlignment(Qt::AlignCenter);
            empty->setMinimumHeight(180);
            empty->setStyleSheet(
                "color: #F4F8FB; background: #0D2235; border: 1px dashed #31536B;"
                " border-radius: 12px;");
            bodyLayout->addWidget(empty);
        }
        bodyLayout->addStretch();
    };

    QObject::connect(search, &QLineEdit::textChanged,
                     &dialog, [refreshCards](const QString &) {
        refreshCards();
    });
    refreshCards();
    scroll->setWidget(body);
    root->addWidget(scroll, 1);

    QPushButton *close = new QPushButton("Đóng");
    close->setObjectName("SecondaryBtn");
    close->setMinimumHeight(40);
    QObject::connect(close, &QPushButton::clicked, &dialog, &QDialog::accept);
    root->addWidget(close, 0, Qt::AlignRight);
    dialog.exec();
}

void MainWindow::customerJoinQueue()
{
    if (currentCustomer.isEmpty()) {
        QMessageBox::information(this, "Hàng đợi", "Hãy đăng nhập trước.");
        return;
    }
    if (readPipeFile("hotels.txt").isEmpty()) {
        QMessageBox::information(this, "Hàng đợi", "Chưa có khách sạn.");
        return;
    }
    QString hotelId;
    if (!chooseHotelForBooking(this, hotelId, "Chọn khách sạn vào hàng đợi"))
        return;

    QString hotelName = hotelId;
    for (const QStringList &hotel : readPipeFile("hotels.txt"))
        if (hotel.size() >= 2 && hotel[0] == hotelId) {
            hotelName = hotel[1];
            break;
        }

    QDialog dialog(this);
    dialog.setWindowTitle("Yêu cầu phục vụ");
    dialog.resize(580, 390);
    dialog.setStyleSheet("QDialog { background: #061522; }");
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    layout->setContentsMargins(24, 20, 24, 20);
    layout->setSpacing(14);
    QLabel *title = new QLabel("Gửi yêu cầu đến lễ tân");
    title->setStyleSheet("font-size: 20px; font-weight: 800;");
    QLabel *hotelLabel = new QLabel("Khách sạn: " + hotelName);
    hotelLabel->setStyleSheet("color: #F4F8FB; background: transparent;");
    QFrame *card = new QFrame;
    card->setStyleSheet(
        "QFrame { background: #0D2235; border: 1px solid #31536B; border-radius: 12px; }");
    QVBoxLayout *cardLayout = new QVBoxLayout(card);
    cardLayout->setContentsMargins(16, 14, 16, 14);
    QLabel *requestLabel = new QLabel("Nội dung yêu cầu:");
    requestLabel->setStyleSheet("font-weight: 700; color: #F4F8FB; background: transparent; border: none;");
    QTextEdit *requestEdit = new QTextEdit;
    requestEdit->setPlaceholderText(
        "Ví dụ: cần mang thêm khăn, gọi xe, hỗ trợ hành lý, yêu cầu tư vấn...");
    requestEdit->setMaximumHeight(150);
    requestEdit->setStyleSheet(
        "QTextEdit { background: #091827; color: #F4F8FB;"
        " border: 1px solid #31536B; border-radius: 9px;"
        " padding: 9px 12px; selection-background-color: #15556F; }"
        "QTextEdit:focus { border: 1px solid #67E8F9; }");
    cardLayout->addWidget(requestLabel);
    cardLayout->addWidget(requestEdit);
    layout->addWidget(title);
    layout->addWidget(hotelLabel);
    layout->addWidget(card);
    QHBoxLayout *buttons = new QHBoxLayout;
    buttons->addStretch();
    QPushButton *cancel = new QPushButton("Hủy");
    cancel->setObjectName("SecondaryBtn");
    QPushButton *submit = new QPushButton("Gửi yêu cầu");
    buttons->addWidget(cancel);
    buttons->addWidget(submit);
    layout->addLayout(buttons);
    QObject::connect(cancel, &QPushButton::clicked, &dialog, &QDialog::reject);

    QObject::connect(submit, &QPushButton::clicked, &dialog, [&] {
        const QString request = requestEdit->toPlainText().trimmed();
        if (request.isEmpty() || request.contains('|')) {
            QMessageBox::warning(&dialog, "Yêu cầu",
                                 "Vui lòng nhập nội dung yêu cầu hợp lệ.");
            return;
        }
        QList<QStringList> queue = readPipeFile("waiting_queue.txt");
        int nextId = 1;
        for (const QStringList &row : queue)
            if (!row.isEmpty())
                nextId = qMax(nextId, row[0].toInt() + 1);
        queue.append({
            QString::number(nextId), hotelId, request, currentCustomer,
            "0", QString::number(QDateTime::currentSecsSinceEpoch())
        });
        saveLines("waiting_queue.txt", queue);
        waitingQueue.append(currentCustomer + " tại " + hotelName);
        int hotelPosition = 0;
        for (const QStringList &row : queue)
            if (row.size() >= 5 && row[1] == hotelId && row[4] == "0")
                ++hotelPosition;
        dialog.accept();
        QMessageBox::information(this, "Hàng đợi",
                                 QString("Đã gửi yêu cầu tại %1.\nVị trí hàng đợi: %2")
                                     .arg(hotelName).arg(hotelPosition));
    });
    dialog.exec();
}
