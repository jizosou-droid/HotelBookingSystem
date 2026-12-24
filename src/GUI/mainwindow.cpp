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
        for (int i = 0; i < 90; ++i) {
            Snowflake flake;
            flake.x = (i * 37 % 997) / 997.0;
            flake.y = (i * 61 % 991) / 991.0;
            flake.speed = 0.0007 + (i % 8) * 0.00012;
            flake.size = 2 + (i % 4);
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
            painter.setBrush(QColor(255, 248, 220, 190));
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

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);

        // Card background with subtle border
        painter.setPen(QPen(QColor("#725826"), 1));
        painter.setBrush(QColor("#18150F"));
        painter.drawRoundedRect(rect().adjusted(0, 0, -1, -1), 14, 14);

        const int padX = 24;
        painter.setPen(QColor("#B9E6FF"));
        painter.setFont(QFont("Segoe UI", 12, QFont::Bold));
        painter.drawText(QRectF(padX, 16, width() - 280, 24),
                         Qt::AlignLeft | Qt::AlignVCenter,
                         "Biá»ƒu Ä‘á»“ doanh thu 6 thÃ¡ng gáº§n Ä‘Ã¢y");

        // Legend aligned neatly on the right
        const int legendY = 21;
        painter.setFont(QFont("Segoe UI", 9, QFont::Medium));
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor("#E2C271"));
        painter.drawRoundedRect(QRectF(width() - 240, legendY, 12, 12), 3, 3);
        painter.setPen(QColor("#A8DFFF"));
        painter.drawText(QRectF(width() - 222, legendY - 3, 108, 18),
                         Qt::AlignLeft | Qt::AlignVCenter, "Doanh thu phÃ²ng");

        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor("#B9E6FF"));
        painter.drawRoundedRect(QRectF(width() - 106, legendY, 12, 12), 3, 3);
        painter.setPen(QColor("#A8DFFF"));
        painter.drawText(QRectF(width() - 88, legendY - 3, 68, 18),
                         Qt::AlignLeft | Qt::AlignVCenter, "Dá»‹ch vá»¥");

        const QLocale vietnamese(QLocale::Vietnamese, QLocale::Vietnam);
        painter.setFont(QFont("Segoe UI", 9));
        painter.setPen(QColor("#A8DFFF"));
        painter.drawText(QRectF(padX, 44, width() - padX * 2, 20),
                         Qt::AlignLeft | Qt::AlignVCenter,
                         QString("Tá»•ng cá»™ng: %1 VND   â€¢   Tiá»n phÃ²ng: %2 VND   â€¢   Dá»‹ch vá»¥ hoÃ n thÃ nh: %3 VND")
                             .arg(vietnamese.toString(qRound64(totalRevenue)),
                                  vietnamese.toString(qRound64(totalReceivable)),
                                  vietnamese.toString(qRound64(totalPaidService))));

        // Divider
        painter.setPen(QPen(QColor("#725826"), 1));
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
            QPen gridPen(tick == 0 ? QColor("#C89B45") : QColor("#725826"), 1);
            if (tick > 0)
                gridPen.setStyle(Qt::DashLine);
            painter.setPen(gridPen);
            painter.drawLine(QPointF(plot.left(), y), QPointF(plot.right(), y));
            painter.setPen(QColor("#A8DFFF"));
            painter.drawText(QRectF(12, y - 9, 96, 18), Qt::AlignRight | Qt::AlignVCenter,
                             vietnamese.toString(qRound64(axisMaximum * fraction)));
        }

        if (!hasData) {
            painter.setPen(QColor("#A8DFFF"));
            painter.setFont(QFont("Segoe UI", 10, QFont::Medium));
            painter.drawText(plot, Qt::AlignCenter,
                             "ChÆ°a cÃ³ doanh thu phÃ¡t sinh trong 6 thÃ¡ng gáº§n Ä‘Ã¢y");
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
                painter.setPen(QColor("#B9E6FF"));
                painter.setFont(QFont("Segoe UI", 8, QFont::DemiBold));
                painter.drawText(QRectF(plot.left() + i * slot,
                                        plot.bottom() - totalHeight - 22,
                                        slot, 18),
                                 Qt::AlignHCenter | Qt::AlignVCenter,
                                 vietnamese.toString(qRound64(roomValue + serviceValue)));
            }
            painter.setFont(QFont("Segoe UI", 9, QFont::Medium));
            painter.setPen(QColor("#A8DFFF"));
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
    dialog.setStyleSheet("QDialog { background: #15120C; }");
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    layout->setContentsMargins(22, 18, 22, 18);
    layout->setSpacing(12);
    QLabel *heading = new QLabel(title);
    heading->setStyleSheet("font-size: 20px; font-weight: 800; color: #0F172A;");
    QLabel *description = new QLabel(subtitle);
    description->setStyleSheet("color: #64748B;");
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
            " background: #18150F; color: #B9E6FF; border: 1px solid #725826;"
            " border-radius: 12px; font-size: 13px; font-weight: 600; }"
            "QPushButton:hover { background: #EEF2FF; color: #3730A3;"
            " border: 2px solid #4F46E5; }");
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
    QPushButton *close = new QPushButton("ÄÃ³ng");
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
        {"NÆ°á»›c lá»c",  "chai", "Äá»“ uá»‘ng",              "ðŸ’§", "#E0F2FE", "#0369A1", 10000, "images/nuoc_loc.png"},
        {"NÆ°á»›c ngá»t", "lon",  "Äá»“ uá»‘ng",              "ðŸ¥¤", "#FCE7F3", "#BE185D", 15000, "images/nuoc_ngot.png"},
        {"Bia",       "lon",  "Äá»“ uá»‘ng",              "ðŸº", "#FEF3C7", "#B45309", 35000, "images/bia.png"},
        {"Snack",     "gÃ³i",  "Äá»“ Äƒn nháº¹ & Tiá»‡n Ã­ch", "ðŸ¿", "#FFEDD5", "#C2410C", 20000, "images/snack.png"},
        {"KhÄƒn Æ°á»›t",  "cÃ¡i",  "Äá»“ Äƒn nháº¹ & Tiá»‡n Ã­ch", "ðŸ§»", "#E0E7FF", "#4338CA", 10000, "images/khan_uot.png"}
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
        "QPushButton { background: #1C1810; color: #A8DFFF; border: 1px solid #725826;"
        " border-radius: 8px; font-size: 16px; font-weight: 700; padding: 0; }"
        "QPushButton:hover { background: #E2E8F0; color: #0F172A; }"
        "QPushButton:pressed { background: #CBD5E1; }");

    s.input = new QLineEdit(QString::number(qBound(minVal, initialValue, maxVal)));
    s.input->setFixedSize(50, 32);
    s.input->setAlignment(Qt::AlignCenter);
    s.input->setValidator(new QIntValidator(minVal, maxVal, s.input));
    s.input->setStyleSheet(
        "QLineEdit { background: #1C1810; color: #CFEFFF; border: 1px solid #725826;"
        " border-radius: 8px; font-size: 13px; font-weight: 700; padding: 0 4px; }"
        "QLineEdit:focus { border: 2px solid #4F46E5; }");

    s.plusBtn = new QPushButton("+");
    s.plusBtn->setFixedSize(32, 32);
    s.plusBtn->setCursor(Qt::PointingHandCursor);
    s.plusBtn->setStyleSheet(
        "QPushButton { background: #4F46E5; color: white; border: none;"
        " border-radius: 8px; font-size: 16px; font-weight: 700; padding: 0; }"
        "QPushButton:hover { background: #4338CA; }"
        "QPushButton:pressed { background: #3730A3; }");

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
        parent, title, {}, "áº¢nh (*.png *.jpg *.jpeg *.bmp *.webp)");
    if (source.isEmpty())
        return {};
    QImageReader reader(source);
    if (!reader.canRead()) {
        QMessageBox::warning(parent, "Lá»—i áº£nh", "Tá»‡p khÃ´ng pháº£i áº£nh há»£p lá»‡.");
        return {};
    }

    QDir().mkpath(QApplication::applicationDirPath() + "/images");
    const QString ext = QFileInfo(source).suffix().toLower();
    const QString safePrefix = prefix;
    const QString destination = QApplication::applicationDirPath() + "/images/"
                              + safePrefix + "." + ext;
    QFile::remove(destination);
    if (!QFile::copy(source, destination)) {
        QMessageBox::warning(parent, "Lá»—i áº£nh", "KhÃ´ng thá»ƒ lÆ°u áº£nh vÃ o thÆ° má»¥c á»©ng dá»¥ng.");
        return {};
    }
    return "images/" + safePrefix + "." + ext;
}

static void showHotelsGallery(QWidget *parent)
{
    const QList<QStringList> hotels = readPipeFile("hotels.txt");
    if (hotels.isEmpty()) {
        QMessageBox::information(parent, "KhÃ¡ch sáº¡n", "ChÆ°a cÃ³ khÃ¡ch sáº¡n.");
        return;
    }

    QDialog dialog(parent);
    dialog.setWindowTitle("Danh sÃ¡ch khÃ¡ch sáº¡n");
    dialog.resize(900, 660);
    dialog.setStyleSheet("QDialog { background: #15120C; }");
    QVBoxLayout *dialogLayout = new QVBoxLayout(&dialog);
    dialogLayout->setContentsMargins(24, 20, 24, 20);
    dialogLayout->setSpacing(14);

    QHBoxLayout *header = new QHBoxLayout;
    QVBoxLayout *titleCol = new QVBoxLayout;
    QLabel *title = new QLabel("KhÃ¡m phÃ¡ khÃ¡ch sáº¡n");
    title->setStyleSheet("font-size: 20px; font-weight: 700; color: #0F172A;");
    QLabel *subtitle = new QLabel(QString("Hiá»ƒn thá»‹ táº¥t cáº£ %1 khÃ¡ch sáº¡n trong há»‡ thá»‘ng").arg(hotels.size()));
    subtitle->setStyleSheet("color: #64748B; font-size: 13px;");
    titleCol->addWidget(title);
    titleCol->addWidget(subtitle);
    header->addLayout(titleCol);
    header->addStretch();
    QLineEdit *filterEdit = new QLineEdit;
    filterEdit->setPlaceholderText("TÃ¬m theo tÃªn hoáº·c Ä‘á»‹a chá»‰...");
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
            "QFrame { background: #18150F; border: 1px solid #725826; border-radius: 14px; }"
            "QFrame:hover { border-color: #4F46E5; }");
        QVBoxLayout *cardLayout = new QVBoxLayout(card);
        cardLayout->setContentsMargins(14, 14, 14, 14);
        cardLayout->setSpacing(8);

        QPushButton *image = new QPushButton;
        image->setCursor(Qt::PointingHandCursor);
        image->setFixedHeight(175);
        image->setStyleSheet("background: #E2E8F0; border-radius: 10px; color: #64748B; border: none;");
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
            image->setText("Chá»n khÃ¡ch sáº¡n Ä‘á»ƒ xem phÃ²ng");
            image->setStyleSheet(
                "background: #18150F; color: #B9E6FF; border: 1px dashed #C89B45;"
                " border-radius: 10px; font-size: 13px; font-weight: 700;");
        }

        QHBoxLayout *nameRow = new QHBoxLayout;
        QLabel *codePill = makePillBadge(hotel[0], "#EEF2FF", "#4338CA");
        codePill->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        QLabel *name = new QLabel(hotel[1]);
        name->setWordWrap(true);
        name->setStyleSheet("font-weight: 700; font-size: 15px; color: #0F172A; border: none;");
        nameRow->addWidget(codePill);
        nameRow->addWidget(name, 1);

        QLabel *address = new QLabel("ðŸ“ " + hotel[2]);
        address->setWordWrap(true);
        address->setStyleSheet("color: #64748B; font-size: 13px; border: none;");

        QPushButton *viewRoomsBtn = new QPushButton("Xem danh sÃ¡ch phÃ²ng");
        viewRoomsBtn->setCursor(Qt::PointingHandCursor);
        viewRoomsBtn->setMinimumHeight(36);
        viewRoomsBtn->setStyleSheet(
            "QPushButton { background: #EEF2FF; color: #4338CA; border: none;"
            " border-radius: 8px; font-weight: 600; }"
            "QPushButton:hover { background: #4F46E5; color: white; }");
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
        QMessageBox::information(parent, "KhÃ¡ch sáº¡n", "KhÃ´ng cÃ³ dá»¯ liá»‡u khÃ¡ch sáº¡n há»£p lá»‡.");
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
    QPushButton *closeButton = new QPushButton("ÄÃ³ng");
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
        QMessageBox::information(parent, "PhÃ²ng khÃ¡ch sáº¡n",
                                 "KhÃ¡ch sáº¡n nÃ y hiá»‡n chÆ°a cÃ³ phÃ²ng.");
        return;
    }

    QDialog dialog(parent);
    dialog.setWindowTitle("PhÃ²ng - " + hotelName);
    dialog.resize(900, 660);
    dialog.setStyleSheet("QDialog { background: #15120C; }");
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    layout->setContentsMargins(24, 20, 24, 20);
    layout->setSpacing(14);
    QLabel *title = new QLabel("PhÃ²ng táº¡i " + hotelName);
    title->setStyleSheet("font-size: 20px; font-weight: 700; color: #0F172A;");
    QLabel *subtitle = new QLabel(QString("Tá»•ng cá»™ng %1 phÃ²ng").arg(rooms.size()));
    subtitle->setStyleSheet("color: #64748B; font-size: 13px;");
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
        card->setStyleSheet("QFrame { background: #18150F; border: 1px solid #725826; border-radius: 14px; }");
        QVBoxLayout *cardLayout = new QVBoxLayout(card);
        cardLayout->setContentsMargins(14, 14, 14, 14);
        cardLayout->setSpacing(8);
        QLabel *image = new QLabel;
        image->setAlignment(Qt::AlignCenter);
        image->setFixedHeight(165);
        image->setStyleSheet("background: #E2E8F0; border-radius: 10px; color: #64748B; border: none;");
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
            image->setText("Chá»n phÃ²ng");
            image->setStyleSheet(
                "background: #F1F5F9; color: #4F46E5; border: 1px dashed #A5B4FC;"
                " border-radius: 10px; font-size: 13px; font-weight: 700;");
        }

        QHBoxLayout *topRow = new QHBoxLayout;
        QLabel *info = new QLabel(QString("PhÃ²ng %1").arg(room[0]));
        info->setStyleSheet("font-weight: 700; font-size: 16px; color: #0F172A; border: none;");
        QLabel *status = makePillBadge(room[4] == "1" ? "CÃ²n trá»‘ng" : "ÄÃ£ Ä‘áº·t",
                                       room[4] == "1" ? "#DCFCE7" : "#FEE2E2",
                                       room[4] == "1" ? "#15803D" : "#B91C1C");
        topRow->addWidget(info);
        topRow->addStretch();
        topRow->addWidget(status);

        QLabel *typeLabel = new QLabel("Loáº¡i phÃ²ng: " + room[2]);
        typeLabel->setStyleSheet("color: #475569; font-size: 13px; border: none;");
        QLabel *price = new QLabel(formatMoney(room[3]) + " VND / Ä‘Ãªm");
        price->setStyleSheet("color: #4F46E5; font-size: 15px; font-weight: 700; border: none;");

        cardLayout->addWidget(image);
        cardLayout->addLayout(topRow);
        cardLayout->addWidget(typeLabel);
        cardLayout->addWidget(price);
        grid->addWidget(card, i / 2, i % 2);
    }
    scroll->setWidget(gallery);
    layout->addWidget(scroll, 1);
    QPushButton *closeButton = new QPushButton("ÄÃ³ng");
    closeButton->setMinimumWidth(100);
    layout->addWidget(closeButton, 0, Qt::AlignRight);
    QObject::connect(closeButton, &QPushButton::clicked, &dialog, &QDialog::accept);
    dialog.exec();
}

static void chooseHotelForRooms(QWidget *parent)
{
    const QList<QStringList> hotels = readPipeFile("hotels.txt");
    if (hotels.isEmpty()) {
        QMessageBox::information(parent, "KhÃ¡ch sáº¡n", "ChÆ°a cÃ³ khÃ¡ch sáº¡n.");
        return;
    }

    QDialog dialog(parent);
    dialog.setWindowTitle("Chá»n khÃ¡ch sáº¡n Ä‘á»ƒ xem phÃ²ng");
    dialog.resize(840, 600);
    dialog.setStyleSheet("QDialog { background: #F1F5F9; }");
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    layout->setContentsMargins(24, 20, 24, 20);
    layout->setSpacing(14);
    QLabel *title = new QLabel("Chá»n khÃ¡ch sáº¡n Ä‘á»ƒ xem phÃ²ng");
    title->setStyleSheet("font-size: 20px; font-weight: 700; color: #0F172A;");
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
            "QFrame { background: #18150F; border: 1px solid #725826; border-radius: 14px; }"
            "QFrame:hover { border: 2px solid #C89B45; }");
        QVBoxLayout *cl = new QVBoxLayout(card);
        cl->setContentsMargins(16, 16, 16, 16);
        cl->setSpacing(8);
        QLabel *pill = makePillBadge(hotel[0], "#EEF2FF", "#4338CA");
        pill->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        QLabel *name = new QLabel(hotel[1]);
        name->setWordWrap(true);
        name->setStyleSheet("font-size: 16px; font-weight: 700; color: #0F172A; border: none;");
        QLabel *addr = new QLabel("ðŸ“ " + hotel[2]);
        addr->setWordWrap(true);
        addr->setStyleSheet("color: #64748B; font-size: 13px; border: none;");
        QPushButton *button = new QPushButton("Xem phÃ²ng â†’");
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
    QPushButton *closeButton = new QPushButton("ÄÃ³ng");
    closeButton->setMinimumWidth(100);
    layout->addWidget(closeButton, 0, Qt::AlignRight);
    QObject::connect(closeButton, &QPushButton::clicked, &dialog, &QDialog::reject);
    dialog.exec();
}

static bool chooseHotelForBooking(QWidget *parent, QString &selectedHotelId,
                                   const QString &dialogTitleText = "Chá»n khÃ¡ch sáº¡n Ä‘á»ƒ Ä‘áº·t phÃ²ng")
{
    const QList<QStringList> hotels = readPipeFile("hotels.txt");
    if (hotels.isEmpty()) {
        QMessageBox::information(parent, "Äáº·t phÃ²ng", "ChÆ°a cÃ³ khÃ¡ch sáº¡n.");
        return false;
    }

    QDialog dialog(parent);
    dialog.setWindowTitle("Chá»n khÃ¡ch sáº¡n");
    dialog.resize(900, 660);
    dialog.setStyleSheet("QDialog { background: #F1F5F9; }");
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    layout->setContentsMargins(24, 20, 24, 20);
    layout->setSpacing(14);
    QLabel *title = new QLabel(dialogTitleText);
    title->setStyleSheet("font-size: 20px; font-weight: 700; color: #0F172A;");
    QLabel *sub = new QLabel("Táº¥t cáº£ khÃ¡ch sáº¡n Ä‘á»u hiá»ƒn thá»‹ bÃªn dÆ°á»›i Ä‘á»ƒ báº¡n dá»… chá»n.");
    sub->setStyleSheet("color: #64748B; font-size: 13px;");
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
            "QFrame { background: #18150F; border: 1px solid #725826; border-radius: 14px; }"
            "QFrame:hover { border: 2px solid #C89B45; }");
        QVBoxLayout *cardLayout = new QVBoxLayout(card);
        cardLayout->setContentsMargins(14, 14, 14, 14);
        cardLayout->setSpacing(8);
        QPushButton *image = new QPushButton;
        image->setCursor(Qt::PointingHandCursor);
        image->setFixedHeight(170);
        image->setStyleSheet("background: #E2E8F0; border-radius: 10px; color: #64748B; border: none;");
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
            image->setText("Xem phÃ²ng / Chá»n phÃ²ng");
            image->setStyleSheet(
                "background: #F1F5F9; color: #4F46E5; border: 1px dashed #A5B4FC;"
                " border-radius: 10px; font-size: 13px; font-weight: 700;");
        }

        QHBoxLayout *nameRow = new QHBoxLayout;
        QLabel *codePill = makePillBadge(hotel[0], "#EEF2FF", "#4338CA");
        QLabel *freePill = makePillBadge(
            freeRooms > 0 ? QString("%1 phÃ²ng trá»‘ng").arg(freeRooms) : "Háº¿t phÃ²ng",
            freeRooms > 0 ? "#DCFCE7" : "#FEE2E2",
            freeRooms > 0 ? "#15803D" : "#B91C1C");
        nameRow->addWidget(codePill);
        nameRow->addStretch();
        nameRow->addWidget(freePill);

        QLabel *name = new QLabel(hotel[1]);
        name->setWordWrap(true);
        name->setStyleSheet("font-weight: 700; font-size: 16px; color: #0F172A; border: none;");
        QLabel *address = new QLabel("ðŸ“ " + hotel[2]);
        address->setWordWrap(true);
        address->setStyleSheet("color: #64748B; font-size: 13px; border: none;");
        QPushButton *selectButton = new QPushButton("Chá»n khÃ¡ch sáº¡n nÃ y");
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
    QPushButton *closeButton = new QPushButton("ÄÃ³ng");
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
        QMessageBox::information(parent, "Äáº·t phÃ²ng",
                                 "KhÃ¡ch sáº¡n hiá»‡n khÃ´ng cÃ²n loáº¡i phÃ²ng trá»‘ng.");
        return false;
    }

    QDialog dialog(parent);
    dialog.setWindowTitle("Chá»n loáº¡i phÃ²ng");
    dialog.resize(820, 620);
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    QLabel *title = new QLabel("Chá»n loáº¡i phÃ²ng");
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
        card->setStyleSheet("text-align: left; padding: 10px; background: #18150F; color: #CFEFFF;");
        QVBoxLayout *cardLayout = new QVBoxLayout(card);
        cardLayout->setContentsMargins(10, 10, 10, 10);
        QLabel *image = new QLabel(card);
        image->setAlignment(Qt::AlignCenter);
        image->setMinimumHeight(180);
        image->setStyleSheet("background: #EEF2F7; border-radius: 8px;");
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
                                     + " VND/Ä‘Ãªm\nCÃ²n " + QString::number(available) + " phÃ²ng");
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
    QPushButton *closeButton = new QPushButton("ÄÃ³ng");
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
        QMessageBox::information(parent, "Äáº·t phÃ²ng",
                                 "KhÃ¡ch sáº¡n hiá»‡n khÃ´ng cÃ²n phÃ²ng trá»‘ng.");
        return false;
    }

    QDialog dialog(parent);
    dialog.setWindowTitle("Chá»n phÃ²ng & ThÃ´ng tin Ä‘áº·t phÃ²ng");
    dialog.resize(980, 720);
    dialog.setStyleSheet("QDialog { background: #F1F5F9; }");
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    layout->setContentsMargins(24, 20, 24, 20);
    layout->setSpacing(14);

    // Header bar
    QHBoxLayout *header = new QHBoxLayout;
    QVBoxLayout *titleCol = new QVBoxLayout;
    QLabel *title = new QLabel("Chá»n phÃ²ng táº¡i " + hotelName);
    title->setStyleSheet("font-size: 20px; font-weight: 700; color: #0F172A;");
    QLabel *sub = new QLabel(QString("Hiá»ƒn thá»‹ táº¥t cáº£ %1 phÃ²ng cÃ²n trá»‘ng â€” cÃ³ thá»ƒ chá»n NHIá»€U phÃ²ng cÃ¹ng lÃºc.")
                                 .arg(availableRooms.size()));
    sub->setStyleSheet("color: #64748B; font-size: 13px;");
    titleCol->addWidget(title);
    titleCol->addWidget(sub);
    header->addLayout(titleCol);
    header->addStretch();

    QPushButton *selectAllBtn = new QPushButton("Chá»n táº¥t cáº£");
    QPushButton *clearAllBtn = new QPushButton("Bá» chá»n");
    const QString outlineStyle =
        "QPushButton { background: #18150F; color: #B9E6FF; border: 1px solid #725826;"
        " border-radius: 8px; padding: 7px 14px; font-weight: 600; }"
        "QPushButton:hover { background: #C89B45; color: #171208; border-color: #E2C271; }";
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
    summaryLabel->setStyleSheet("font-size: 14px; font-weight: 700; color: #0F172A;");
    QLabel *totalLabel = new QLabel;
    totalLabel->setStyleSheet("font-size: 17px; font-weight: 700; color: #4F46E5;");

    QuantityStepper nightsStepper;
    auto updateSummary = [&]() {
        const int nights = qMax(1, nightsStepper.value());
        int count = 0;
        double perNight = 0;
        for (int i = 0; i < roomChecks.size(); ++i) {
            const bool checked = roomChecks[i]->isChecked();
            roomCards[i]->setStyleSheet(checked
                ? "QFrame { background: #EEF2FF; border: 2px solid #4F46E5; border-radius: 14px; }"
                : "QFrame { background: #18150F; border: 1px solid #725826; border-radius: 14px; }");
            if (checked) {
                ++count;
                perNight += availableRooms[i][3].toDouble();
            }
        }
        summaryLabel->setText(QString("ÄÃ£ chá»n: %1 phÃ²ng  â€¢  %2 Ä‘Ãªm").arg(count).arg(nights));
        totalLabel->setText(formatMoney(QString::number(perNight * nights, 'f', 0)) + " VND");
    };

    nightsStepper = createQuantityStepper(1, 1, 365, [&](int) { updateSummary(); });

    for (int i = 0; i < availableRooms.size(); ++i) {
        const QStringList &room = availableRooms[i];
        QFrame *card = new QFrame;
        card->setMinimumHeight(290);
        card->setStyleSheet("QFrame { background: #18150F; border: 1px solid #725826; border-radius: 14px; }");
        QVBoxLayout *cl = new QVBoxLayout(card);
        cl->setContentsMargins(12, 12, 12, 12);
        cl->setSpacing(8);

        QLabel *image = new QLabel;
        image->setAlignment(Qt::AlignCenter);
        image->setFixedHeight(145);
        image->setStyleSheet("background: #E2E8F0; border-radius: 10px; color: #64748B; border: none;");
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
            image->setText("Chá»n phÃ²ng");
            image->setStyleSheet(
                "background: #F1F5F9; color: #4F46E5; border: 1px dashed #A5B4FC;"
                " border-radius: 10px; font-size: 13px; font-weight: 700;");
        }

        QHBoxLayout *topRow = new QHBoxLayout;
        QCheckBox *check = new QCheckBox("PhÃ²ng " + room[0]);
        check->setCursor(Qt::PointingHandCursor);
        check->setStyleSheet("QCheckBox { font-size: 15px; font-weight: 700; color: #0F172A; background: transparent; spacing: 8px; }");
        QLabel *statusPill = makePillBadge("Trá»‘ng", "#DCFCE7", "#15803D");
        topRow->addWidget(check);
        topRow->addStretch();
        topRow->addWidget(statusPill);

        QLabel *typeLabel = new QLabel("Loáº¡i: " + room[2]);
        typeLabel->setStyleSheet("color: #475569; font-size: 13px; border: none; background: transparent;");
        QLabel *priceLabel = new QLabel(formatMoney(room[3]) + " VND / Ä‘Ãªm");
        priceLabel->setStyleSheet("color: #4F46E5; font-size: 15px; font-weight: 700; border: none; background: transparent;");

        QPushButton *toggleBtn = new QPushButton("Chá»n phÃ²ng nÃ y");
        toggleBtn->setCursor(Qt::PointingHandCursor);
        toggleBtn->setMinimumHeight(34);
        toggleBtn->setStyleSheet(
            "QPushButton { background: #18150F; color: #B9E6FF; border: 1px solid #725826; border-radius: 8px; font-weight: 600; }"
            "QPushButton:hover { background: #C89B45; color: #171208; }");

        QObject::connect(check, &QCheckBox::toggled, &dialog, [toggleBtn, updateSummary](bool checked) {
            toggleBtn->setText(checked ? "âœ“ ÄÃ£ chá»n" : "Chá»n phÃ²ng nÃ y");
            toggleBtn->setStyleSheet(checked
                ? "QPushButton { background: #4F46E5; color: white; border: none; border-radius: 8px; font-weight: 600; }"
                : "QPushButton { background: #F1F5F9; color: #334155; border: none; border-radius: 8px; font-weight: 600; }"
                  "QPushButton:hover { background: #E0E7FF; color: #4338CA; }");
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
    detailsCard->setStyleSheet("QFrame { background: #18150F; border: 1px solid #725826; border-radius: 14px; }");
    QHBoxLayout *dl = new QHBoxLayout(detailsCard);
    dl->setContentsMargins(18, 14, 18, 14);
    dl->setSpacing(20);

    QLabel *nightsLbl = new QLabel("Sá»‘ Ä‘Ãªm:");
    nightsLbl->setStyleSheet("font-weight: 600; color: #334155; border: none;");
    QLabel *dateLbl = new QLabel("NgÃ y nháº­n phÃ²ng:");
    dateLbl->setStyleSheet("font-weight: 600; color: #334155; border: none;");
    QDateEdit *dateEdit = new QDateEdit(QDate::currentDate().addDays(1));
    dateEdit->setDisplayFormat("dd/MM/yyyy");
    dateEdit->setMinimumDate(QDate::currentDate().addDays(1));
    dateEdit->setCalendarPopup(true);
    dateEdit->setMinimumHeight(34);
    dateEdit->setStyleSheet("QDateEdit { background: #1C1810; color: #CFEFFF; border: 1px solid #725826; border-radius: 8px; padding: 4px 10px; font-weight: 600; }");

    QLabel *timeLbl = new QLabel("Giá» nháº­n dá»± kiáº¿n:");
    timeLbl->setStyleSheet("font-weight: 600; color: #334155; border: none;");
    QTimeEdit *timeEdit = new QTimeEdit(QTime(14, 0));
    timeEdit->setDisplayFormat("HH:mm");
    timeEdit->setMinimumHeight(34);
    timeEdit->setStyleSheet("QTimeEdit { background: #1C1810; color: #CFEFFF; border: 1px solid #725826; border-radius: 8px; padding: 4px 10px; font-weight: 600; }");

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
    footer->setStyleSheet("QFrame { background: #18150F; border: 1px solid #725826; border-radius: 14px; }");
    QHBoxLayout *fl = new QHBoxLayout(footer);
    fl->setContentsMargins(18, 12, 18, 12);
    QVBoxLayout *sumCol = new QVBoxLayout;
    sumCol->setSpacing(2);
    sumCol->addWidget(summaryLabel);
    sumCol->addWidget(totalLabel);
    fl->addLayout(sumCol);
    fl->addStretch();
    QPushButton *cancelBtn = new QPushButton("Há»§y");
    cancelBtn->setStyleSheet(outlineStyle);
    cancelBtn->setMinimumHeight(40);
    QPushButton *confirmBtn = new QPushButton("XÃ¡c nháº­n Ä‘áº·t phÃ²ng");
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
            QMessageBox::information(&dialog, "Äáº·t phÃ²ng", "HÃ£y chá»n Ã­t nháº¥t 1 phÃ²ng.");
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
      paidServiceCardValue(nullptr)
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
    stack->addWidget(createTablePage("KhÃ¡ch sáº¡n",
                                     {"MÃ£ KS", "TÃªn khÃ¡ch sáº¡n", "Äá»‹a chá»‰", "áº¢nh"},
                                     &hotelTable, true));                       // 2
    stack->addWidget(createTablePage("PhÃ²ng",
                                     {"Sá»‘ phÃ²ng", "MÃ£ KS", "Loáº¡i phÃ²ng", "GiÃ¡ / Ä‘Ãªm", "Tráº¡ng thÃ¡i", "áº¢nh"},
                                     &roomTable, true));                        // 3
    stack->addWidget(createTablePage("KhÃ¡ch hÃ ng",
                                     {"TÃ i khoáº£n", "Há» tÃªn", "Sá»‘ Ä‘iá»‡n thoáº¡i"},
                                     &customerTable, true));                    // 4
    stack->addWidget(createTablePage("Äáº·t phÃ²ng",
                                     {"ID", "TÃ i khoáº£n", "MÃ£ KS", "Sá»‘ phÃ²ng", "Sá»‘ Ä‘Ãªm",
                                      "Tá»•ng tiá»n", "NgÃ y nháº­n", "Giá» nháº­n dá»± kiáº¿n",
                                      "Tráº¡ng thÃ¡i",
                                      "Thá»i gian check-in", "Thá»i gian check-out"},
                                     &bookingTable, true));                     // 5
    stack->addWidget(createTablePage("ÄÃ¡nh giÃ¡",
                                     {"TÃ i khoáº£n", "MÃ£ KS", "Sá»‘ phÃ²ng", "Sá»‘ sao", "Nháº­n xÃ©t"},
                                     &reviewTable, false));                     // 6
    stack->addWidget(createCustomerPortalPage());                               // 7
    stack->addWidget(createEmployeePortalPage());                               // 8
    stack->addWidget(createTablePage("Dá»‹ch vá»¥",
                                     {"MÃ£ DV", "TÃªn dá»‹ch vá»¥", "Loáº¡i", "ÄÆ¡n giÃ¡", "Tráº¡ng thÃ¡i"},
                                     &serviceTable, true));                     // 9

    mainLayout->addWidget(stack, 1);
    setCentralWidget(central);
    SnowfallWidget *snowfall = new SnowfallWidget(this);
    snowfall->setGeometry(rect());
    snowfall->raise();

    setStyleSheet(R"(
        QMainWindow, QWidget {
            background: #12100C;
            color: #CFEFFF;
            font-family: "Segoe UI", sans-serif;
            font-size: 13px;
        }
        #Sidebar {
            background: #090806;
        }
        #Sidebar QLabel {
            color: #F8FAFC;
            background: transparent;
        }
        #Sidebar QPushButton {
            color: #A8DFFF;
            background: transparent;
            border: none;
            text-align: left;
            padding: 10px 14px;
            border-radius: 10px;
            font-size: 13px;
            font-weight: 500;
        }
        #Sidebar QPushButton:hover {
            background: #2A2113;
            color: #B9E6FF;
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
            background: #1C1810;
            color: #CFEFFF;
            border: 1px solid #725826;
            border-radius: 9px;
            padding: 8px 12px;
        }
        QLineEdit:focus, QTextEdit:focus, QDateEdit:focus, QTimeEdit:focus {
            border: 2px solid #C89B45;
        }
        QTableWidget {
            background: #18150F;
            border: none;
            gridline-color: #3A3020;
            alternate-background-color: #211C12;
            selection-background-color: #4A3820;
            selection-color: #B9E6FF;
        }
        QHeaderView::section {
            background: #211C12;
            color: #A8DFFF;
            border: none;
            border-bottom: 1px solid #725826;
            padding: 11px 10px;
            font-weight: 700;
            font-size: 12px;
        }
        QTableWidget::item {
            padding: 8px 10px;
            border-bottom: 1px solid #3A3020;
            color: #CFEFFF;
        }
        QTableWidget::item:selected {
            background: #4A3820;
            color: #B9E6FF;
        }
        QPushButton {
            background: #C89B45;
            color: #171208;
            border: none;
            border-radius: 9px;
            padding: 8px 16px;
            font-weight: 600;
            font-size: 13px;
        }
        QPushButton:hover { background: #E2C271; }
        QPushButton:pressed { background: #A77C2E; }
        QPushButton:disabled { background: #CBD5E1; color: #64748B; }
        QPushButton#SecondaryBtn {
            background: #18150F;
            color: #B9E6FF;
            border: 1px solid #725826;
        }
        QPushButton#SecondaryBtn:hover { background: #2A2113; border-color: #C89B45; }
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
            border: 1px solid #725826;
            border-radius: 12px;
            background: #18150F;
            top: -1px;
        }
        QTabBar::tab {
            background: transparent;
            color: #A8DFFF;
            padding: 10px 20px;
            margin-right: 4px;
            border-bottom: 3px solid transparent;
            font-weight: 600;
            font-size: 13px;
        }
        QTabBar::tab:selected {
            color: #F2C86B;
            border-bottom: 3px solid #C89B45;
        }
        QTabBar::tab:hover {
            color: #B9E6FF;
        }
        QDialog { background: #15120C; }
        QScrollArea { border: none; background: transparent; }
        QScrollBar:vertical {
            background: transparent; width: 8px; margin: 2px;
        }
        QScrollBar::handle:vertical {
            background: #CBD5E1; min-height: 28px; border-radius: 4px;
        }
        QScrollBar::handle:vertical:hover { background: #94A3B8; }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }
        QScrollBar:horizontal {
            background: transparent; height: 8px; margin: 2px;
        }
        QScrollBar::handle:horizontal {
            background: #CBD5E1; min-width: 28px; border-radius: 4px;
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
    refreshAll();
    updateAccessControl();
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
        "background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #6366F1, stop:1 #0EA5E9);"
        "color: white; border-radius: 11px; font-size: 20px; font-weight: 800;");
    QVBoxLayout *brandTextCol = new QVBoxLayout;
    brandTextCol->setSpacing(1);
    QLabel *logo = new QLabel("HOTELHUB");
    logo->setStyleSheet("font-size: 15px; font-weight: 800; color: white; letter-spacing: 1px;");
    QLabel *logoSub = new QLabel("Hospitality Suite");
    logoSub->setStyleSheet("font-size: 11px; color: #94A3B8;");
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
        "QFrame { background: #211C12; border: 1px solid #725826; border-radius: 12px; }");
    QVBoxLayout *pl = new QVBoxLayout(profileCard);
    pl->setContentsMargins(12, 10, 12, 10);
    pl->setSpacing(2);
    sidebarUserName = new QLabel("ChÆ°a Ä‘Äƒng nháº­p");
    sidebarUserName->setStyleSheet("font-size: 13px; font-weight: 700; color: white; border: none;");
    sidebarUserRole = new QLabel("KhÃ¡ch");
    sidebarUserRole->setStyleSheet("font-size: 11px; color: #A8BFFF; font-weight: 700; border: none;");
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

    QPushButton *dashboard = addNav("  â—‰   Tá»•ng quan");
    QPushButton *hotels = addNav("  â–£   KhÃ¡ch sáº¡n");
    QPushButton *rooms = addNav("  â–¤   PhÃ²ng");
    QPushButton *customers = addNav("  â™™   KhÃ¡ch hÃ ng");
    QPushButton *bookings = addNav("  âœ“   Äáº·t phÃ²ng");
    QPushButton *reviews = addNav("  â˜…   ÄÃ¡nh giÃ¡");
    QPushButton *services = addNav("  âœ¦   Dá»‹ch vá»¥");
    employeeNavButton = addNav("  â™§   Khu vá»±c nhÃ¢n viÃªn");
    QPushButton *serveQueue = addNav("  â‡¥   Phá»¥c vá»¥ hÃ ng Ä‘á»£i");
    customerPortalButton = addNav("  â˜º   Khu vá»±c khÃ¡ch hÃ ng");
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
    refreshButton = addNav("  â†»   LÃ m má»›i dá»¯ liá»‡u");
    connect(refreshButton, &QPushButton::clicked, this, &MainWindow::refreshAll);
    logoutButton = addNav("  âŽ‹   ÄÄƒng xuáº¥t");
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
    page->setStyleSheet("background: #090806;");
    QHBoxLayout *outer = new QHBoxLayout(page);
    outer->setContentsMargins(40, 40, 40, 40);
    outer->addStretch();

    QFrame *shell = new QFrame;
    shell->setMaximumWidth(960);
    shell->setMinimumWidth(780);
    shell->setMaximumHeight(560);
    shell->setStyleSheet(
        "QFrame#LoginShell { background: #15120C; border-radius: 20px; border: 1px solid #7A5A1F; }");
    shell->setObjectName("LoginShell");
    QHBoxLayout *shellLayout = new QHBoxLayout(shell);
    shellLayout->setContentsMargins(0, 0, 0, 0);
    shellLayout->setSpacing(0);

    // Left hero branding panel
    QFrame *hero = new QFrame;
    hero->setMinimumWidth(380);
    hero->setStyleSheet(
        "QFrame { background: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
        " stop:0 #090806, stop:0.55 #171208, stop:1 #3A2A12);"
        " border-top-left-radius: 20px; border-bottom-left-radius: 20px; }");
    QVBoxLayout *hl = new QVBoxLayout(hero);
    hl->setContentsMargins(40, 46, 36, 42);
    hl->setSpacing(14);

    QLabel *badge = new QLabel("HOTELHUB SUITE");
    badge->setStyleSheet(
        "background: rgba(122,15,15,0.55); color: #B9E6FF; border: 1px solid #C89B45; border-radius: 12px;"
        "padding: 5px 12px; font-size: 11px; font-weight: 700; letter-spacing: 1px;");
    badge->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

    QLabel *heroTitle = new QLabel("Quáº£n lÃ½ khÃ¡ch sáº¡n\nchuyÃªn nghiá»‡p &\nhiá»‡n Ä‘áº¡i.");
    heroTitle->setStyleSheet(
        "background: transparent; color: white; font-size: 28px; font-weight: 800;");
    QLabel *heroSub = new QLabel(
        "Ná»n táº£ng tÃ­ch há»£p Ä‘áº·t phÃ²ng Ä‘a lá»±a chá»n, gá»i Ä‘á»“ Äƒn & tiá»‡n Ã­ch "
        "theo menu trá»±c quan vÃ  nháº¯n tin CSKH thá»i gian thá»±c.");
    heroSub->setWordWrap(true);
    heroSub->setStyleSheet(
        "background: transparent; color: #CBD5E1; font-size: 13px;");

    hl->addWidget(badge);
    hl->addSpacing(8);
    hl->addWidget(heroTitle);
    hl->addWidget(heroSub);
    hl->addSpacing(14);

    for (const QString feature : {
             "âœ“  Hiá»ƒn thá»‹ & chá»n nhiá»u phÃ²ng / dá»‹ch vá»¥ cÃ¹ng lÃºc",
             "âœ“  Menu Ä‘á»“ dÃ¹ng & nÆ°á»›c uá»‘ng cÃ³ giÃ¡ + nÃºt tÄƒng/giáº£m",
             "âœ“  ThÃ´ng bÃ¡o tin nháº¯n khÃ¡ch hÃ ng rÃµ nÃ©t tá»©c thÃ¬"
         }) {
        QLabel *fl = new QLabel(feature);
        fl->setStyleSheet("background: transparent; color: #E9D7A3; font-size: 13px; font-weight: 500;");
        hl->addWidget(fl);
    }
    hl->addStretch();

    QLabel *ver = new QLabel("PhiÃªn báº£n Desktop â€¢ Qt 6");
    ver->setStyleSheet("background: transparent; color: #94A3B8; font-size: 11px;");
    QFrame *christmasDecor = new QFrame(hero);
    christmasDecor->setFixedHeight(90);
    christmasDecor->setStyleSheet(
        "QFrame { background: rgba(20,62,40,0.75);"
        " border: 1px solid #C89B45; border-radius: 12px; }");
    QHBoxLayout *christmasLayout = new QHBoxLayout(christmasDecor);
    christmasLayout->setContentsMargins(12, 10, 12, 10);
    QLabel *tree = new QLabel("ðŸŽ„");
    tree->setStyleSheet("font-size: 34px; background: transparent;");
    QLabel *gifts = new QLabel("ðŸŽ");
    gifts->setStyleSheet("font-size: 28px; background: transparent;");
    QLabel *lights = new QLabel("âœ¦  â€¢  âœ¦  â€¢  âœ¦");
    lights->setStyleSheet(
        "color: #F2C86B; font-size: 18px; font-weight: 800;"
        " background: transparent;");
    christmasLayout->addWidget(tree);
    christmasLayout->addWidget(lights, 1);
    christmasLayout->addWidget(gifts);
    hl->addWidget(christmasDecor);
    hl->addWidget(ver);

    // Right sign-in form panel
    QWidget *formPanel = new QWidget;
    formPanel->setStyleSheet(
        "background: #15120C;"
        "border-top-right-radius: 20px;"
        "border-bottom-right-radius: 20px;");
    QVBoxLayout *fl = new QVBoxLayout(formPanel);
    fl->setContentsMargins(46, 52, 46, 46);
    fl->setSpacing(12);

    QLabel *title = new QLabel("ÄÄƒng nháº­p há»‡ thá»‘ng");
    title->setStyleSheet("font-size: 24px; font-weight: 800; color: #F2C86B; background: transparent;");
    QLabel *description = new QLabel("Nháº­p tÃ i khoáº£n Ä‘á»ƒ tá»± Ä‘á»™ng vÃ o Ä‘Ãºng khu vá»±c (Quáº£n trá»‹ / NhÃ¢n viÃªn / KhÃ¡ch hÃ ng).");
    description->setWordWrap(true);
    description->setStyleSheet("color: #BFAF82; font-size: 13px; background: transparent;");

    QLabel *userLbl = new QLabel("TÃ i khoáº£n");
    userLbl->setStyleSheet("font-weight: 600; color: #A8DFFF; background: transparent;");
    loginUsernameEdit = new QLineEdit;
    loginUsernameEdit->setPlaceholderText("VÃ­ dá»¥: admin, nhanvien, customer...");
    loginUsernameEdit->setMinimumHeight(44);

    QLabel *passLbl = new QLabel("Máº­t kháº©u");
    passLbl->setStyleSheet("font-weight: 600; color: #A8DFFF; background: transparent;");
    loginPasswordEdit = new QLineEdit;
    loginPasswordEdit->setPlaceholderText("Nháº­p máº­t kháº©u");
    loginPasswordEdit->setEchoMode(QLineEdit::Password);
    loginPasswordEdit->setMinimumHeight(44);

    QPushButton *loginButton = new QPushButton("ÄÄƒng nháº­p ngay");
    loginButton->setMinimumHeight(46);
    loginButton->setCursor(Qt::PointingHandCursor);
    loginButton->setStyleSheet(
        "QPushButton { background: #C89B45; color: #171208; border-radius: 10px;"
        " font-size: 14px; font-weight: 700; }"
        "QPushButton:hover { background: #E2C271; }"
        "QPushButton:pressed { background: #A77C2E; }");

    QPushButton *customerRegister = new QPushButton("Táº¡o tÃ i khoáº£n khÃ¡ch hÃ ng má»›i");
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
    outer->addWidget(shell);
    outer->addStretch();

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
    QLabel *title = new QLabel("Báº£ng Ä‘iá»u khiá»ƒn tá»•ng quan");
    title->setStyleSheet("font-size: 22px; font-weight: 800; color: #0F172A;");
    QLabel *sub = new QLabel("Theo dÃµi hiá»‡u suáº¥t khÃ¡ch sáº¡n, Ä‘áº·t phÃ²ng, dá»‹ch vá»¥ vÃ  doanh thu");
    sub->setStyleSheet("color: #64748B; font-size: 13px;");
    titleCol->addWidget(title);
    titleCol->addWidget(sub);

    searchEdit = new QLineEdit;
    searchEdit->setPlaceholderText("ðŸ”  TÃ¬m kiáº¿m nhanh trÃªn táº¥t cáº£ báº£ng...");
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
            "QFrame { background: #18150F; border: 1px solid #725826;"
            " border-top: 3px solid %1; border-radius: 13px; }").arg(accentColor));
        QVBoxLayout *cl = new QVBoxLayout(card);
        cl->setContentsMargins(16, 12, 16, 12);
        cl->setSpacing(6);
        QHBoxLayout *headerRow = new QHBoxLayout;
        QLabel *label = new QLabel(titleText);
        label->setStyleSheet("color: #64748B; font-size: 11px; font-weight: 700; border: none; background: transparent;");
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
            "color: #0F172A; font-size: %1px; font-weight: 800; border: none; background: transparent;")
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
    opsGrid->addWidget(makeStatCard("KHÃCH Sáº N", &hotelCardValue, "#4F46E5", "ðŸ¨", "#EEF2FF", false), 0, 0);
    opsGrid->addWidget(makeStatCard("PHÃ’NG", &roomCardValue, "#0EA5E9", "ðŸ›", "#E0F2FE", false), 0, 1);
    opsGrid->addWidget(makeStatCard("KHÃCH HÃ€NG", &customerCardValue, "#F59E0B", "ðŸ‘¥", "#FEF3C7", false), 0, 2);
    opsGrid->addWidget(makeStatCard("LÆ¯á»¢T Äáº¶T PHÃ’NG", &bookingCardValue, "#EC4899", "ðŸ“‹", "#FCE7F3", false), 0, 3);
    opsGrid->addWidget(makeStatCard("ÄANG LÆ¯U TRÃš", &checkedInCardValue, "#0284C7", "ðŸ”‘", "#E0F2FE", false), 1, 0);
    opsGrid->addWidget(makeStatCard("ÄÃƒ CHECK-OUT", &checkedOutCardValue, "#16A34A", "âœ“", "#DCFCE7", false), 1, 1);
    opsGrid->addWidget(makeStatCard("Dá»ŠCH Vá»¤ HOáº T Äá»˜NG", &serviceCardValue, "#D97706", "âœ¦", "#FEF3C7", false), 1, 2);
    opsGrid->addWidget(makeStatCard("DV ÄÃƒ XÃC NHáº¬N", &serviceConfirmedCardValue, "#7C3AED", "â˜…", "#EDE9FE", false), 1, 3);
    layout->addLayout(opsGrid);

    // Revenue highlight row (3 columns)
    QGridLayout *revGrid = new QGridLayout;
    revGrid->setHorizontalSpacing(14);
    revGrid->addWidget(makeStatCard("Tá»”NG DOANH THU", &totalRevenueCardValue, "#4F46E5", "â‚«", "#EEF2FF", true), 0, 0);
    revGrid->addWidget(makeStatCard("DOANH THU PHÃ’NG (CHECK-OUT)", &checkoutReceivableCardValue, "#16A34A", "âŒ‚", "#DCFCE7", true), 0, 1);
    revGrid->addWidget(makeStatCard("DOANH THU Dá»ŠCH Vá»¤ HOÃ€N THÃ€NH", &paidServiceCardValue, "#F59E0B", "â˜…", "#FEF3C7", true), 0, 2);
    layout->addLayout(revGrid);

    revenueChart = new RevenueChartWidget;
    layout->addWidget(revenueChart, 1);
    return page;
}

QWidget *MainWindow::createCustomerPortalPage()
{
    QWidget *page = new QWidget;
    page->setStyleSheet("background: #12100C;");
    QVBoxLayout *outer = new QVBoxLayout(page);
    outer->setContentsMargins(0, 0, 0, 0);

    QScrollArea *scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setStyleSheet("QScrollArea { border: none; background: #12100C; }");
    QWidget *content = new QWidget;
    content->setStyleSheet("background: #12100C;");
    QVBoxLayout *layout = new QVBoxLayout(content);
    layout->setContentsMargins(28, 22, 28, 24);
    layout->setSpacing(18);

    // Welcome Header Card
    QFrame *hero = new QFrame;
    hero->setStyleSheet(
        "QFrame { background: qlineargradient(x1:0, y1:0, x2:1, y2:0,"
        " stop:0 #17120A, stop:0.55 #2A2113, stop:1 #5A451F);"
        " border: 1px solid #A8843D; border-radius: 16px; }");
    QHBoxLayout *heroLayout = new QHBoxLayout(hero);
    heroLayout->setContentsMargins(24, 18, 24, 18);
    heroLayout->setSpacing(16);

    QVBoxLayout *welcomeCol = new QVBoxLayout;
    welcomeCol->setSpacing(4);
    QLabel *customerTitle = new QLabel("Khu vá»±c khÃ¡ch hÃ ng");
    customerTitle->setStyleSheet("color: #B9E6FF; font-size: 22px; font-weight: 800; background: transparent;");
    customerSessionLabel = new QLabel("ChÆ°a Ä‘Äƒng nháº­p");
    customerSessionLabel->setStyleSheet("color: #A8DFFF; font-size: 13px; background: transparent;");
    welcomeCol->addWidget(customerTitle);
    welcomeCol->addWidget(customerSessionLabel);
    heroLayout->addLayout(welcomeCol);
    heroLayout->addStretch();

    auto makeMiniStat = [](const QString &lbl, QLabel **out) -> QWidget * {
        QFrame *f = new QFrame;
        f->setStyleSheet("QFrame { background: #211C12; border: 1px solid #725826; border-radius: 12px; }");
        f->setMinimumWidth(112);
        QVBoxLayout *vl = new QVBoxLayout(f);
        vl->setContentsMargins(14, 10, 14, 10);
        vl->setSpacing(2);
        QLabel *v = new QLabel("0");
        v->setStyleSheet("color: #B9E6FF; font-size: 20px; font-weight: 800; background: transparent;");
        QLabel *t = new QLabel(lbl);
        t->setStyleSheet("color: #A8DFFF; font-size: 11px; background: transparent;");
        vl->addWidget(v);
        vl->addWidget(t);
        *out = v;
        return f;
    };
    heroLayout->addWidget(makeMiniStat("Äang lÆ°u trÃº", &custStayCountValue));
    heroLayout->addWidget(makeMiniStat("DV Ä‘ang xá»­ lÃ½", &custServiceCountValue));
    heroLayout->addWidget(makeMiniStat("Tin nháº¯n má»›i", &custUnreadMsgValue));
    layout->addWidget(hero);

    // Prominent unread notification banner for Customer
    customerUnreadBanner = new QFrame;
    customerUnreadBanner->setVisible(false);
    customerUnreadBanner->setStyleSheet(
        "QFrame { background: #FEF2F2; border: 2px solid #DC2626; border-radius: 12px; }");
    QHBoxLayout *cbLayout = new QHBoxLayout(customerUnreadBanner);
    cbLayout->setContentsMargins(16, 12, 16, 12);
    customerUnreadBannerLabel = new QLabel("Báº¡n cÃ³ tin nháº¯n má»›i tá»« lá»… tÃ¢n!");
    customerUnreadBannerLabel->setStyleSheet(
        "color: #991B1B; font-size: 14px; font-weight: 700; border: none; background: transparent;");
    QPushButton *openCustChat = new QPushButton("Xem tin nháº¯n ngay");
    openCustChat->setCursor(Qt::PointingHandCursor);
    openCustChat->setStyleSheet(
        "QPushButton { background: #DC2626; color: white; border-radius: 8px; padding: 8px 16px; font-weight: 700; }"
        "QPushButton:hover { background: #B91C1C; }");
    connect(openCustChat, &QPushButton::clicked, this, &MainWindow::customerCare);
    cbLayout->addWidget(customerUnreadBannerLabel);
    cbLayout->addStretch();
    cbLayout->addWidget(openCustChat);
    layout->addWidget(customerUnreadBanner);

    auto makeSectionTitle = [](const QString &t) {
        QLabel *l = new QLabel(t);
        l->setStyleSheet("font-size: 14px; font-weight: 700;         color: #B9E6FF; margin-top: 4px;");
        return l;
    };

    auto makeActionCard = [](const QString &icon, const QString &iconBg, const QString &iconFg,
                             const QString &titleText, const QString &desc,
                             QPushButton **btnOut = nullptr) -> QFrame * {
        QFrame *card = new QFrame;
        card->setMinimumHeight(138);
        card->setStyleSheet(
            "QFrame { background: white; border: 1px solid #E2E8F0; border-radius: 14px; }"
            "QFrame:hover { border-color: #4F46E5; }");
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
        t->setStyleSheet("font-size: 15px; font-weight: 700; color: #B9E6FF; border: none; background: transparent;");
        QLabel *d = new QLabel(desc);
        d->setWordWrap(true);
        d->setStyleSheet("font-size: 12px; color: #A8DFFF; border: none; background: transparent;");
        QPushButton *btn = new QPushButton("Má»Ÿ");
        btn->setCursor(Qt::PointingHandCursor);
        btn->setMinimumHeight(34);
        btn->setStyleSheet(
            "QPushButton { background: #211C12; color: #B9E6FF; border: 1px solid #725826;"
            " border-radius: 8px; font-weight: 600; padding: 6px 14px; }"
            "QPushButton:hover { background: #C89B45; color: #171208; }");
        cl->addLayout(topRow);
        cl->addWidget(t);
        cl->addWidget(d);
        cl->addStretch();
        cl->addWidget(btn);
        if (btnOut) *btnOut = btn;
        return card;
    };

    // Section 1: KhÃ¡m phÃ¡ & Äáº·t phÃ²ng
    layout->addWidget(makeSectionTitle("KhÃ¡m phÃ¡ & Äáº·t phÃ²ng"));
    QGridLayout *g1 = new QGridLayout;
    g1->setSpacing(14);
    QPushButton *btnHotels = nullptr, *btnRooms = nullptr, *btnBook = nullptr, *btnQueue = nullptr;
    g1->addWidget(makeActionCard("ðŸ¨", "#EEF2FF", "#4F46E5", "Xem khÃ¡ch sáº¡n", "Duyá»‡t hÃ¬nh áº£nh vÃ  thÃ´ng tin toÃ n bá»™ khÃ¡ch sáº¡n", &btnHotels), 0, 0);
    g1->addWidget(makeActionCard("ðŸ›", "#E0F2FE", "#0284C7", "Xem phÃ²ng", "Xem loáº¡i phÃ²ng, giÃ¡/Ä‘Ãªm vÃ  tÃ¬nh tráº¡ng trá»‘ng", &btnRooms), 0, 1);
    g1->addWidget(makeActionCard("ðŸ“…", "#DCFCE7", "#16A34A", "Äáº·t phÃ²ng", "Chá»n NHIá»€U phÃ²ng cÃ¹ng lÃºc ngay trÃªn mÃ n hÃ¬nh", &btnBook), 0, 2);
    g1->addWidget(makeActionCard("â³", "#FEF3C7", "#D97706", "VÃ o hÃ ng Ä‘á»£i", "ÄÄƒng kÃ½ chá» Æ°u tiÃªn khi khÃ¡ch sáº¡n Ä‘Ã´ng", &btnQueue), 0, 3);
    layout->addLayout(g1);

    // Section 2: LÆ°u trÃº & Dá»‹ch vá»¥
    layout->addWidget(makeSectionTitle("LÆ°u trÃº & Dá»‹ch vá»¥"));
    QGridLayout *g2 = new QGridLayout;
    g2->setSpacing(14);
    QPushButton *btnReqService = nullptr, *btnCancelService = nullptr,
                *btnCancelBooking = nullptr, *btnHistory = nullptr, *btnReview = nullptr;
    g2->addWidget(makeActionCard("ðŸ½", "#FEF3C7", "#B45309", "Äáº·t dá»‹ch vá»¥ & Äá»“ dÃ¹ng", "Menu Ä‘á»“ Äƒn/nÆ°á»›c uá»‘ng (+/-) vÃ  chá»n nhiá»u dá»‹ch vá»¥", &btnReqService), 0, 0);
    g2->addWidget(makeActionCard("ðŸ§¾", "#EDE9FE", "#7C3AED", "YÃªu cáº§u dá»‹ch vá»¥ cá»§a tÃ´i", "Xem vÃ  há»§y nhiá»u yÃªu cáº§u Ä‘ang chá»/Ä‘Ã£ duyá»‡t", &btnCancelService), 0, 1);
    g2->addWidget(makeActionCard("âœ–", "#FEE2E2", "#DC2626", "Há»§y booking", "Chá»n vÃ  há»§y má»™t hoáº·c nhiá»u booking chÆ°a check-in", &btnCancelBooking), 0, 2);
    g2->addWidget(makeActionCard("ðŸ“–", "#E0F2FE", "#0369A1", "Lá»‹ch sá»­ Ä‘áº·t phÃ²ng", "Theo dÃµi cÃ¡c Ä‘Æ¡n Ä‘Ã£ Ä‘áº·t, check-in, check-out", &btnHistory), 1, 0);
    g2->addWidget(makeActionCard("â˜…", "#FCE7F3", "#BE185D", "ÄÃ¡nh giÃ¡ phÃ²ng", "Cháº¥m sao vÃ  gá»­i nháº­n xÃ©t cho cÃ¡c phÃ²ng Ä‘Ã£ á»Ÿ", &btnReview), 1, 1);
    QPushButton *btnRestaurant = nullptr;
    g2->addWidget(makeActionCard("ðŸœ", "#FFF7ED", "#C2410C",
                                 "HÃ´m nay Äƒn gÃ¬?",
                                 "TÃ¬m mÃ³n, xem quÃ¡n theo rating vÃ  má»Ÿ Google Maps",
                                 &btnRestaurant), 1, 2);
    layout->addLayout(g2);

    // Section 3: Há»— trá»£ & TÃ i khoáº£n
    layout->addWidget(makeSectionTitle("Há»— trá»£ & TÃ i khoáº£n"));
    QGridLayout *g3 = new QGridLayout;
    g3->setSpacing(14);
    QPushButton *btnAccount = nullptr;
    g3->addWidget(makeActionCard("ðŸ’¬", "#DCFCE7", "#15803D", "ChÄƒm sÃ³c khÃ¡ch hÃ ng", "Gá»i Ä‘iá»‡n hoáº·c nháº¯n tin trá»±c tiáº¿p vá»›i lá»… tÃ¢n", &customerCareButton), 0, 0);
    g3->addWidget(makeActionCard("âš™", "#F1F5F9", "#334155", "Cáº­p nháº­t tÃ i khoáº£n", "Thay Ä‘á»•i há» tÃªn vÃ  sá»‘ Ä‘iá»‡n thoáº¡i cÃ¡ nhÃ¢n", &btnAccount), 0, 1);
    layout->addLayout(g3);
    layout->addStretch();

    btnBook->setText("Äáº·t phÃ²ng ngay");
    btnBook->setStyleSheet("QPushButton { background: #4F46E5; color: white; border: none; border-radius: 8px; font-weight: 700; padding: 6px 14px; } QPushButton:hover { background: #4338CA; }");
    btnReqService->setText("Má»Ÿ menu dá»‹ch vá»¥");
    btnReqService->setStyleSheet("QPushButton { background: #D97706; color: white; border: none; border-radius: 8px; font-weight: 700; padding: 6px 14px; } QPushButton:hover { background: #B45309; }");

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
    QLabel *employeeTitle = new QLabel("Khu vá»±c nhÃ¢n viÃªn");
    employeeTitle->setStyleSheet("font-size: 22px; font-weight: 800; color: #0F172A;");
    employeeSessionLabel = new QLabel("ChÆ°a Ä‘Äƒng nháº­p");
    employeeSessionLabel->setStyleSheet("color: #64748B; font-size: 13px;");
    titleCol->addWidget(employeeTitle);
    titleCol->addWidget(employeeSessionLabel);
    header->addLayout(titleCol);
    header->addStretch();

    employeeRegisterButton = new QPushButton("+ Táº¡o tÃ i khoáº£n NV");
    employeeRegisterButton->setCursor(Qt::PointingHandCursor);
    employeeRegisterButton->setMinimumHeight(40);
    employeeRegisterButton->setObjectName("SecondaryBtn");

    QPushButton *manageEmployeesButton = new QPushButton("Quáº£n lÃ½ tÃ i khoáº£n NV");
    manageEmployeesButton->setCursor(Qt::PointingHandCursor);
    manageEmployeesButton->setMinimumHeight(40);
    manageEmployeesButton->setObjectName("SecondaryBtn");

    employeeInboxButton = new QPushButton("ðŸ’¬  Há»™p thÆ° CSKH");
    employeeInboxButton->setCursor(Qt::PointingHandCursor);
    employeeInboxButton->setMinimumHeight(40);

    QPushButton *employeeAccount = new QPushButton("âš™  TÃ i khoáº£n");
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
    employeeUnreadBannerLabel = new QLabel("ðŸ””  Báº¡n cÃ³ tin nháº¯n má»›i tá»« khÃ¡ch hÃ ng!");
    employeeUnreadBannerLabel->setStyleSheet(
        "color: #991B1B; font-size: 14px; font-weight: 700; border: none; background: transparent;");
    QPushButton *openInboxNow = new QPushButton("Má»Ÿ há»™p thÆ° ngay â†’");
    openInboxNow->setCursor(Qt::PointingHandCursor);
    openInboxNow->setStyleSheet(
        "QPushButton { background: #DC2626; color: white; border-radius: 8px;"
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
            "QFrame { background: #18150F; border: 1px solid #725826;"
            " border-left: 4px solid %1; border-radius: 11px; }").arg(accent));
        QVBoxLayout *vl = new QVBoxLayout(f);
        vl->setContentsMargins(14, 10, 14, 10);
        vl->setSpacing(2);
        QLabel *t = new QLabel(lbl);
        t->setStyleSheet("color: #64748B; font-size: 11px; font-weight: 700; border: none; background: transparent;");
        QLabel *v = new QLabel("0");
        v->setStyleSheet("color: #0F172A; font-size: 20px; font-weight: 800; border: none; background: transparent;");
        vl->addWidget(t);
        vl->addWidget(v);
        *out = v;
        return f;
    };
    kpiRow->addWidget(makeEmpCard("CHá»œ CHECK-IN", &empPendingCheckInValue, "#F59E0B"), 0, 0);
    kpiRow->addWidget(makeEmpCard("ÄANG LÆ¯U TRÃš", &empCheckedInValue, "#0284C7"), 0, 1);
    kpiRow->addWidget(makeEmpCard("Dá»ŠCH Vá»¤ CHá»œ DUYá»†T", &empPendingServiceValue, "#7C3AED"), 0, 2);
    kpiRow->addWidget(makeEmpCard("TIN NHáº®N CHÆ¯A Äá»ŒC", &empUnreadMsgValue, "#DC2626"), 0, 3);
    layout->addLayout(kpiRow);

    // Tabbed workspace
    employeeTabs = new QTabWidget;

    // Tab 1: Bookings
    QWidget *bookingTab = new QWidget;
    bookingTab->setStyleSheet("background: #18150F;");
    QVBoxLayout *btLayout = new QVBoxLayout(bookingTab);
    btLayout->setContentsMargins(16, 14, 16, 14);
    btLayout->setSpacing(12);
    QHBoxLayout *bActions = new QHBoxLayout;
    QPushButton *employeeCheckIn = new QPushButton("âœ“  Check-in");
    QPushButton *employeeCheckOut = new QPushButton("âŽ‹  Check-out");
    QPushButton *employeeInvoice = new QPushButton("ðŸ§¾  Xuáº¥t hÃ³a Ä‘Æ¡n");
    QPushButton *employeeQueue = new QPushButton("â³  Phá»¥c vá»¥ hÃ ng Ä‘á»£i");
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
        {"ID", "TÃ i khoáº£n", "MÃ£ KS", "Sá»‘ phÃ²ng", "Loáº¡i phÃ²ng",
         "Sá»‘ Ä‘Ãªm", "Tá»•ng tiá»n", "NgÃ y nháº­n", "Thá»i gian Ä‘áº·t", "Tráº¡ng thÃ¡i"});
    employeeBookingTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    employeeBookingTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    employeeBookingTable->setAlternatingRowColors(true);
    employeeBookingTable->verticalHeader()->setVisible(false);
    employeeBookingTable->horizontalHeader()->setStretchLastSection(true);
    employeeBookingTable->horizontalHeader()->setMinimumHeight(42);
    employeeBookingTable->verticalHeader()->setDefaultSectionSize(42);
    btLayout->addWidget(employeeBookingTable, 1);
    employeeTabs->addTab(bookingTab, "Quáº£n lÃ½ Ä‘áº·t phÃ²ng");

    // Tab 2: Service requests
    QWidget *serviceTab = new QWidget;
    serviceTab->setStyleSheet("background: #18150F;");
    QVBoxLayout *stLayout = new QVBoxLayout(serviceTab);
    stLayout->setContentsMargins(16, 14, 16, 14);
    stLayout->setSpacing(12);
    QHBoxLayout *sActions = new QHBoxLayout;
    QPushButton *approveService = new QPushButton("âœ“  Duyá»‡t yÃªu cáº§u");
    QPushButton *rejectService = new QPushButton("âœ–  Tá»« chá»‘i");
    QPushButton *completeService = new QPushButton("â˜…  XÃ¡c nháº­n hoÃ n thÃ nh");
    approveService->setObjectName("SuccessBtn");
    rejectService->setObjectName("DangerBtn");
    for (QPushButton *b : {approveService, rejectService, completeService}) {
        b->setMinimumHeight(38);
        b->setCursor(Qt::PointingHandCursor);
        sActions->addWidget(b);
    }
    sActions->addStretch();
    QLabel *multiHint = new QLabel("Máº¹o: giá»¯ Ctrl Ä‘á»ƒ chá»n nhiá»u dÃ²ng, hoáº·c báº¥m nÃºt Ä‘á»ƒ má»Ÿ danh sÃ¡ch chá»n nhiá»u.");
    multiHint->setStyleSheet("color: #64748B; font-size: 12px;");
    sActions->addWidget(multiHint);
    stLayout->addLayout(sActions);

    employeeServiceTable = new QTableWidget;
    employeeServiceTable->setColumnCount(11);
    employeeServiceTable->setHorizontalHeaderLabels(
        {"MÃ£ YC", "Booking", "KhÃ¡ch hÃ ng", "MÃ£ KS", "Dá»‹ch vá»¥",
         "Sá»‘ lÆ°á»£ng", "ÄÆ¡n vá»‹", "Tá»•ng tiá»n", "Ghi chÃº", "Tráº¡ng thÃ¡i",
         "Thá»i gian Ä‘áº·t"});
    employeeServiceTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    employeeServiceTable->setSelectionMode(QAbstractItemView::ExtendedSelection);
    employeeServiceTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    employeeServiceTable->setAlternatingRowColors(true);
    employeeServiceTable->verticalHeader()->setVisible(false);
    employeeServiceTable->horizontalHeader()->setStretchLastSection(true);
    employeeServiceTable->horizontalHeader()->setMinimumHeight(42);
    employeeServiceTable->verticalHeader()->setDefaultSectionSize(42);
    stLayout->addWidget(employeeServiceTable, 1);
    employeeTabs->addTab(serviceTab, "YÃªu cáº§u dá»‹ch vá»¥");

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
    titleLabel->setStyleSheet("font-size: 22px; font-weight: 800; color: #0F172A;");
    QLabel *sub = new QLabel("Quáº£n lÃ½ dá»¯ liá»‡u " + title.toLower() + " trong há»‡ thá»‘ng");
    sub->setStyleSheet("color: #64748B; font-size: 13px;");
    titleCol->addWidget(titleLabel);
    titleCol->addWidget(sub);
    top->addLayout(titleCol);
    top->addStretch();

    if (hasAddButton) {
        QPushButton *add = new QPushButton("+ ThÃªm má»›i");
        add->setCursor(Qt::PointingHandCursor);
        add->setMinimumHeight(38);
        if (title == "KhÃ¡ch sáº¡n")
            connect(add, &QPushButton::clicked, this, &MainWindow::addHotel);
        else if (title == "PhÃ²ng")
            connect(add, &QPushButton::clicked, this, &MainWindow::addRoom);
        else if (title == "KhÃ¡ch hÃ ng")
            connect(add, &QPushButton::clicked, this, &MainWindow::addCustomer);
        else if (title == "Äáº·t phÃ²ng")
            connect(add, &QPushButton::clicked, this, &MainWindow::addBooking);
        else if (title == "Dá»‹ch vá»¥")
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
    if (title == "KhÃ¡ch sáº¡n") {
        addAction("Sá»­a", &MainWindow::editHotel);
        addAction("XÃ³a", &MainWindow::deleteHotel, "DangerBtn");
    } else if (title == "PhÃ²ng") {
        addAction("Sá»­a", &MainWindow::editRoom);
        addAction("XÃ³a", &MainWindow::deleteRoom, "DangerBtn");
    } else if (title == "KhÃ¡ch hÃ ng") {
        addAction("Sá»­a", &MainWindow::editCustomer);
        addAction("XÃ³a", &MainWindow::deleteCustomer, "DangerBtn");
    } else if (title == "Äáº·t phÃ²ng") {
        addAction("Sá»­a", &MainWindow::editBooking);
        addAction("Há»§y", &MainWindow::cancelBooking, "DangerBtn");
        addAction("XÃ³a", &MainWindow::deleteBooking, "DangerBtn");
    } else if (title == "Dá»‹ch vá»¥") {
        addAction("Sá»­a", &MainWindow::editService);
        addAction("XÃ³a", &MainWindow::deleteService, "DangerBtn");
        addAction("Duyá»‡t yÃªu cáº§u", &MainWindow::approveServiceRequest, "SuccessBtn");
        addAction("Tá»« chá»‘i yÃªu cáº§u", &MainWindow::rejectServiceRequest, "DangerBtn");
        addAction("Quáº£n lÃ½ Ä‘á»“ dÃ¹ng & áº£nh", &MainWindow::manageAmenityMenu);
    }
    layout->addLayout(top);

    QFrame *tableCard = new QFrame;
    tableCard->setStyleSheet("QFrame { background: #18150F; border: 1px solid #725826; border-radius: 14px; }");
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
        QMessageBox::warning(this, "Lá»—i", "KhÃ´ng thá»ƒ lÆ°u " + fileName);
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
                value = value.isEmpty() ? "ChÆ°a cÃ³" : "CÃ³ áº£nh";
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
            displayed[4] = (displayed[4] == "1") ? "Trá»‘ng" : "ÄÃ£ Ä‘áº·t";
        if (displayed.size() >= 6)
            displayed[5] = displayed[5].isEmpty() ? "ChÆ°a cÃ³" : "CÃ³ áº£nh";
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
        const QString status = row[12] == "1" ? "ÄÃ£ check-out"
            : row[6] == "0" ? "ÄÃ£ há»§y"
            : row[7] == "1" ? "ÄÃ£ check-in"
            : row[3] == "0" ? "ChÆ°a cÃ³ phÃ²ng" : "Chá» check-in";
        const QString displayedRoom = row[3] == "0" ? "ChÆ°a cÃ³ phÃ²ng" : row[3];
        QString checkinTime = "ChÆ°a check-in";
        if (row[7] == "1") {
            bool timestampOk = false;
            const qint64 timestamp = row[9].toLongLong(&timestampOk);
            const QDateTime checkedInAt = timestampOk && timestamp > 0
                ? QDateTime::fromSecsSinceEpoch(timestamp) : QDateTime();
            checkinTime = checkedInAt.isValid()
                ? checkedInAt.toString("dd/MM/yyyy HH:mm:ss")
                : "KhÃ´ng cÃ³ dá»¯ liá»‡u";
        }
        QString checkoutTime = "ChÆ°a check-out";
        if (row[12] == "1") {
            bool timestampOk = false;
            const qint64 timestamp = row[13].toLongLong(&timestampOk);
            const QDateTime checkedOutAt = timestampOk && timestamp > 0
                ? QDateTime::fromSecsSinceEpoch(timestamp) : QDateTime();
            checkoutTime = checkedOutAt.isValid()
                ? checkedOutAt.toString("dd/MM/yyyy HH:mm:ss")
                : "KhÃ´ng cÃ³ dá»¯ liá»‡u";
        }
        const QString arrivalTime = row[14].isEmpty() ? "ChÆ°a chá»n" : row[14];
        bool bookingTimeOk = false;
        const qint64 bookingTimestamp = originalFieldCount >= 9
            ? row[8].toLongLong(&bookingTimeOk) : 0;
        const QString bookingTime = bookingTimeOk && bookingTimestamp > 0
            ? QDateTime::fromSecsSinceEpoch(bookingTimestamp)
                  .toString("dd/MM/yyyy HH:mm:ss")
            : "KhÃ´ng cÃ³ dá»¯ liá»‡u";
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
        const QColor statusColor = row[12] == "1" ? QColor("#218838")
                                  : row[6] == "0" ? QColor("#B42318")
                                  : row[7] == "1" ? QColor("#1769AA")
                                  : row[3] == "0" ? QColor("#A15C00")
                                                  : QColor("#596579");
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
            employeeInboxButton->setText(QString("ðŸ””  Há»™p thÆ° CSKH  (%1 Má»šI)").arg(empUnread));
            employeeInboxButton->setStyleSheet(
                "QPushButton { background: #DC2626; color: white; border: 2px solid #991B1B;"
                " border-radius: 9px; padding: 8px 16px; font-weight: 800; }"
                "QPushButton:hover { background: #B91C1C; }");
        } else {
            employeeInboxButton->setText("ðŸ’¬  Há»™p thÆ° CSKH");
            employeeInboxButton->setStyleSheet(
                "QPushButton { background: #4F46E5; color: white; border: none;"
                " border-radius: 9px; padding: 8px 16px; font-weight: 600; }"
                "QPushButton:hover { background: #4338CA; }");
        }
    }
    if (employeeUnreadBanner && employeeUnreadBannerLabel) {
        employeeUnreadBanner->setVisible(empUnread > 0);
        if (empUnread > 0)
            employeeUnreadBannerLabel->setText(
                QString("ðŸ””  THÃ”NG BÃO: Báº¡n cÃ³ %1 tin nháº¯n má»›i tá»« khÃ¡ch hÃ ng Ä‘ang chá» pháº£n há»“i!")
                    .arg(empUnread));
    }
    if (employeeNavButton) {
        if (empUnread > 0) {
            employeeNavButton->setText(QString("  ðŸ””  Khu vá»±c nhÃ¢n viÃªn  (%1)").arg(empUnread));
            employeeNavButton->setProperty("hasUnread", true);
        } else {
            employeeNavButton->setText("  â™§   Khu vá»±c nhÃ¢n viÃªn");
            employeeNavButton->setProperty("hasUnread", false);
        }
        employeeNavButton->style()->unpolish(employeeNavButton);
        employeeNavButton->style()->polish(employeeNavButton);
    }
    if (empUnreadMsgValue) {
        empUnreadMsgValue->setText(QString::number(empUnread));
        empUnreadMsgValue->setStyleSheet(empUnread > 0
            ? "color: #DC2626; font-size: 20px; font-weight: 800; border: none; background: transparent;"
            : "color: #0F172A; font-size: 20px; font-weight: 800; border: none; background: transparent;");
    }

    // Customer Care Button + Prominent Alert Banner + Sidebar Nav Badge
    if (customerCareButton) {
        if (custUnread > 0) {
            customerCareButton->setText(QString("ðŸ””  Xem %1 tin nháº¯n má»›i").arg(custUnread));
            customerCareButton->setStyleSheet(
                "QPushButton { background: #DC2626; color: white; border: none;"
                " border-radius: 8px; font-weight: 700; padding: 6px 14px; }"
                "QPushButton:hover { background: #B91C1C; }");
        } else {
            customerCareButton->setText("Má»Ÿ CSKH");
            customerCareButton->setStyleSheet(
                "QPushButton { background: #F1F5F9; color: #334155; border: none;"
                " border-radius: 8px; font-weight: 600; padding: 6px 14px; }"
                "QPushButton:hover { background: #4F46E5; color: white; }");
        }
    }
    if (customerUnreadBanner && customerUnreadBannerLabel) {
        customerUnreadBanner->setVisible(custUnread > 0);
        if (custUnread > 0)
            customerUnreadBannerLabel->setText(
                QString("ðŸ””  THÃ”NG BÃO: Báº¡n cÃ³ %1 tin nháº¯n má»›i tá»« lá»… tÃ¢n!")
                    .arg(custUnread));
    }
    if (customerPortalButton) {
        if (custUnread > 0) {
            customerPortalButton->setText(QString("  ðŸ””  Khu vá»±c khÃ¡ch  (%1)").arg(custUnread));
            customerPortalButton->setProperty("hasUnread", true);
        } else {
            customerPortalButton->setText("  â˜º   Khu vá»±c khÃ¡ch hÃ ng");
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
        employeeTabs->setTabText(0, QString("Quáº£n lÃ½ Ä‘áº·t phÃ²ng  (%1)").arg(bookings.size()));
        employeeTabs->setTabText(1, pendingServices > 0
            ? QString("YÃªu cáº§u dá»‹ch vá»¥  (%1 chá» duyá»‡t)").arg(pendingServices)
            : QString("YÃªu cáº§u dá»‹ch vá»¥  (%1)").arg(requests.size()));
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
                                           ? "ChÆ°a Ä‘Äƒng nháº­p"
                                           : QString("Xin chÃ o, %1 (@%2)").arg(fullName, currentCustomer));
    }
    if (employeeSessionLabel) {
        QString empInfo = "ChÆ°a Ä‘Äƒng nháº­p nhÃ¢n viÃªn";
        if (currentAdmin) {
            empInfo = "Quyá»n Quáº£n trá»‹ viÃªn â€¢ ToÃ n bá»™ há»‡ thá»‘ng khÃ¡ch sáº¡n";
        } else if (!currentEmployee.isEmpty()) {
            QString fullName = currentEmployee;
            QString hotelId;
            for (const QStringList &e : readPipeFile("employees.txt"))
                if (e.size() >= 3 && e[0] == currentEmployee) {
                    fullName = e[2];
                    if (e.size() >= 5) hotelId = e[4];
                    break;
                }
            empInfo = QString("Xin chÃ o, %1 (@%2)%3")
                          .arg(fullName, currentEmployee,
                               hotelId.isEmpty() ? "" : "  â€¢  Phá»¥ trÃ¡ch: " + hotelId);
        }
        employeeSessionLabel->setText(empInfo);
    }
    if (sidebarUserName && sidebarUserRole) {
        if (currentAdmin) {
            sidebarUserName->setText("Quáº£n trá»‹ viÃªn");
            sidebarUserRole->setText("ADMIN â€¢ @admin");
        } else if (!currentEmployee.isEmpty()) {
            sidebarUserName->setText(currentEmployee);
            sidebarUserRole->setText("NHÃ‚N VIÃŠN Lá»„ TÃ‚N");
        } else if (!currentCustomer.isEmpty()) {
            sidebarUserName->setText(currentCustomer);
            sidebarUserRole->setText("KHÃCH HÃ€NG");
        } else {
            sidebarUserName->setText("ChÆ°a Ä‘Äƒng nháº­p");
            sidebarUserRole->setText("KhÃ¡ch");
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
        QMessageBox::information(this, "Chá»n dá»¯ liá»‡u", "HÃ£y chá»n má»™t dÃ²ng trÆ°á»›c.");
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
        const QString status = rows[r][4] == "1" ? "Äang hoáº¡t Ä‘á»™ng" : "Táº¡m dá»«ng";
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
        QString serviceName = "Dá»‹ch vá»¥ #" + request[2];
        for (const QStringList &service : services)
            if (service.size() >= 2 && service[0] == request[2]) {
                serviceName = service[1];
                break;
            }
        const QString approvalStatus = request[8];
        const QString status = approvalStatus == "1" ? "ÄÃ£ duyá»‡t"
                             : approvalStatus == "2" ? "ÄÃ£ tá»« chá»‘i"
                             : approvalStatus == "3" ? "ÄÃ£ há»§y"
                             : approvalStatus == "4" ? "ÄÃ£ hoÃ n thÃ nh"
                                                     : "Chá» duyá»‡t";
        const QString note = request.size() >= 12 ? request[11] : "";
        bool requestTimeOk = false;
        const qint64 requestTimestamp = request.size() >= 13
            ? request[12].toLongLong(&requestTimeOk) : 0;
        const QString requestTime = requestTimeOk && requestTimestamp > 0
            ? QDateTime::fromSecsSinceEpoch(requestTimestamp)
                  .toString("dd/MM/yyyy HH:mm:ss")
            : "KhÃ´ng cÃ³ dá»¯ liá»‡u";
        const QStringList displayed = {
            request[0], request[1], request[3], hotelId, serviceName,
            request.size() >= 10 ? request[9] : "",
            request.size() >= 11 ? request[10] : "",
            request.size() >= 8 ? formatMoney(request[7]) : "0",
            note, status, requestTime
        };
        for (int c = 0; c < displayed.size(); ++c)
            employeeServiceTable->setItem(r, c, new QTableWidgetItem(displayed[c]));
        const QColor statusColor = approvalStatus == "4" ? QColor("#218838")
                                 : approvalStatus == "1" ? QColor("#1769AA")
                                 : approvalStatus == "0" || approvalStatus.isEmpty()
                                     ? QColor("#A15C00")
                                     : QColor("#B42318");
        employeeServiceTable->item(r, 9)->setForeground(statusColor);
    }
}

void MainWindow::manageAmenityMenu()
{
    if (!currentAdmin) {
        QMessageBox::information(this, "Quáº£n lÃ½ Ä‘á»“ dÃ¹ng",
                                 "Chá»©c nÄƒng nÃ y chá»‰ dÃ nh cho quáº£n trá»‹ viÃªn.");
        return;
    }

    QList<AmenityMenuItem> items = loadAmenityMenu();
    QDialog dialog(this);
    dialog.setWindowTitle("Quáº£n lÃ½ Ä‘á»“ dÃ¹ng & áº£nh máº·t hÃ ng");
    dialog.resize(980, 620);
    dialog.setStyleSheet("QDialog { background: #F1F5F9; }");
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    layout->setContentsMargins(22, 18, 22, 18);
    layout->setSpacing(12);

    QLabel *title = new QLabel("Danh má»¥c Ä‘á»“ dÃ¹ng khÃ¡ch sáº¡n");
    title->setStyleSheet("font-size: 20px; font-weight: 800; color: #0F172A;");
    QLabel *subtitle = new QLabel(
        "ThÃªm loáº¡i Ä‘á»“ dÃ¹ng, nháº­p giÃ¡ vÃ  chá»n áº£nh Ä‘á»ƒ khÃ¡ch hÃ ng dá»… nháº­n diá»‡n.");
    subtitle->setStyleSheet("color: #64748B;");
    layout->addWidget(title);
    layout->addWidget(subtitle);

    QTableWidget *table = new QTableWidget;
    table->setColumnCount(6);
    table->setHorizontalHeaderLabels(
        {"TÃªn máº·t hÃ ng", "ÄÆ¡n vá»‹", "Danh má»¥c", "GiÃ¡", "áº¢nh", "Tráº¡ng thÃ¡i"});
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
                               item.imagePath.isEmpty() ? "ChÆ°a cÃ³ áº£nh" : item.imagePath));
            table->setItem(i, 5, new QTableWidgetItem("Hiá»ƒn thá»‹"));
        }
    };
    refreshTable();

    auto editItem = [&dialog, this, &items, &refreshTable](int index) {
        AmenityMenuItem item = index >= 0 ? items[index] : AmenityMenuItem{};
        bool ok = false;
        const QString name = QInputDialog::getText(
            &dialog, index >= 0 ? "Sá»­a Ä‘á»“ dÃ¹ng" : "ThÃªm Ä‘á»“ dÃ¹ng",
            "TÃªn máº·t hÃ ng:", QLineEdit::Normal, item.name, &ok).trimmed();
        if (!ok || name.isEmpty() || name.contains('|'))
            return;
        const QString unit = QInputDialog::getText(
            &dialog, "ÄÆ¡n vá»‹", "VÃ­ dá»¥: chai, lon, gÃ³i, cÃ¡i:",
            QLineEdit::Normal, item.unit.isEmpty() ? "cÃ¡i" : item.unit, &ok).trimmed();
        if (!ok || unit.isEmpty() || unit.contains('|'))
            return;
        const QStringList categories = {"Äá»“ uá»‘ng", "Äá»“ Äƒn nháº¹", "Vá»‡ sinh cÃ¡ nhÃ¢n",
                                        "Tiá»‡n Ã­ch phÃ²ng", "Äá»“ Äƒn nháº¹ & Tiá»‡n Ã­ch"};
        QString category;
        if (!chooseVisibleCard(&dialog, "Danh má»¥c",
                               "Chá»n danh má»¥c:",
                               categories, category))
            return;
        const double price = QInputDialog::getDouble(
            &dialog, "GiÃ¡", "GiÃ¡ bÃ¡n:", item.price, 0, 100000000, 0, &ok);
        if (!ok)
            return;

        if (QMessageBox::question(&dialog, "áº¢nh máº·t hÃ ng",
                                   "Báº¡n cÃ³ muá»‘n chá»n áº£nh cho máº·t hÃ ng nÃ y?",
                                   QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {
            QString safeName = name;
            safeName.replace(QRegularExpression("[^a-zA-Z0-9_-]"), "_");
            const QString imagePath = chooseAndStoreImage(
                &dialog, "Chá»n áº£nh máº·t hÃ ng",
                "amenity_" + safeName);
            if (!imagePath.isEmpty())
                item.imagePath = imagePath;
        }

        item.name = name;
        item.unit = unit;
        item.category = category;
        item.price = price;
        if (item.iconText.isEmpty()) item.iconText = "ðŸ›";
        if (item.iconBg.isEmpty()) item.iconBg = "#E0E7FF";
        if (item.iconFg.isEmpty()) item.iconFg = "#4338CA";

        if (index >= 0)
            items[index] = item;
        else
            items.append(item);
        saveAmenityMenu(items);
        refreshTable();
    };

    QHBoxLayout *buttons = new QHBoxLayout;
    QPushButton *add = new QPushButton("+ ThÃªm Ä‘á»“ dÃ¹ng");
    QPushButton *edit = new QPushButton("Sá»­a");
    edit->setObjectName("SecondaryBtn");
    QPushButton *remove = new QPushButton("XÃ³a");
    remove->setObjectName("DangerBtn");
    QPushButton *close = new QPushButton("ÄÃ³ng");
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
            QMessageBox::information(&dialog, "Chá»n máº·t hÃ ng",
                                     "HÃ£y chá»n má»™t dÃ²ng cáº§n sá»­a.");
            return;
        }
        editItem(row);
    });
    QObject::connect(remove, &QPushButton::clicked, &dialog, [&] {
        const int row = table->currentRow();
        if (row < 0) {
            QMessageBox::information(&dialog, "Chá»n máº·t hÃ ng",
                                     "HÃ£y chá»n má»™t dÃ²ng cáº§n xÃ³a.");
            return;
        }
        if (QMessageBox::question(&dialog, "XÃ³a Ä‘á»“ dÃ¹ng",
                                  "Báº¡n cÃ³ cháº¯c muá»‘n xÃ³a \"" + items[row].name + "\"?")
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
    const QString id = QInputDialog::getText(this, "ThÃªm dá»‹ch vá»¥", "MÃ£ dá»‹ch vá»¥:",
                                             QLineEdit::Normal, "", &ok).trimmed();
    if (!ok || id.isEmpty())
        return;
    const QString name = QInputDialog::getText(this, "ThÃªm dá»‹ch vá»¥", "TÃªn dá»‹ch vá»¥:",
                                               QLineEdit::Normal, "", &ok).trimmed();
    if (!ok || name.isEmpty())
        return;
    const QStringList types = {"ROOM_SERVICE", "HOUSEKEEPING", "AMENITY", "LAUNDRY",
                               "SPA", "RESTAURANT", "LUGGAGE", "LATE_CHECKOUT",
                               "CONCIERGE", "MOTORBIKE", "CAR_RENTAL",
                               "CHAUFFEUR", "RIDE", "SHUTTLE"};
    QString type;
    if (!chooseVisibleCard(this, "ThÃªm dá»‹ch vá»¥",
                           "Chá»n loáº¡i dá»‹ch vá»¥:",
                           types, type))
        return;
    const double price = QInputDialog::getDouble(this, "ThÃªm dá»‹ch vá»¥",
                                                 "ÄÆ¡n giÃ¡:", 0, 0, 100000000, 0, &ok);
    if (!ok)
        return;
    if (id.contains('|') || name.contains('|') || type.contains('|')) {
        QMessageBox::warning(this, "Dá»¯ liá»‡u khÃ´ng há»£p lá»‡",
                             "ThÃ´ng tin dá»‹ch vá»¥ khÃ´ng Ä‘Æ°á»£c chá»©a kÃ½ tá»± |.");
        return;
    }
    QList<QStringList> rows = readPipeFile("services.txt");
    for (const QStringList &row : rows)
        if (!row.isEmpty() && row[0] == id) {
            QMessageBox::warning(this, "TrÃ¹ng dá»¯ liá»‡u", "MÃ£ dá»‹ch vá»¥ Ä‘Ã£ tá»“n táº¡i.");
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
        const QString name = QInputDialog::getText(this, "Sá»­a dá»‹ch vá»¥", "TÃªn:",
                                                   QLineEdit::Normal, record[1], &ok).trimmed();
        if (!ok)
            return;
        const double price = QInputDialog::getDouble(this, "Sá»­a dá»‹ch vá»¥", "ÄÆ¡n giÃ¡:",
                                                     record[3].toDouble(), 0, 100000000,
                                                     0, &ok);
        if (!ok)
            return;
        const QStringList states = {"Táº¡m dá»«ng", "Äang hoáº¡t Ä‘á»™ng"};
        QString state;
        if (!chooseVisibleCard(this, "Sá»­a dá»‹ch vá»¥",
                               "Chá»n tráº¡ng thÃ¡i:",
                               states, state))
            return;
        if (name.isEmpty() || name.contains('|')) {
            QMessageBox::warning(this, "Dá»¯ liá»‡u khÃ´ng há»£p lá»‡", "TÃªn dá»‹ch vá»¥ khÃ´ng há»£p lá»‡.");
            return;
        }
        record[1] = name;
        record[3] = QString::number(price, 'f', 0);
        record[4] = state == "Äang hoáº¡t Ä‘á»™ng" ? "1" : "0";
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
    if (QMessageBox::question(this, "XÃ³a dá»‹ch vá»¥",
                              "XÃ¡c nháº­n xÃ³a dá»‹ch vá»¥ nÃ y?")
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
        QMessageBox::information(this, "Dá»‹ch vá»¥", "HÃ£y Ä‘Äƒng nháº­p tÃ i khoáº£n khÃ¡ch hÃ ng.");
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
        QMessageBox::information(this, "Dá»‹ch vá»¥",
                                 "Báº¡n cáº§n cÃ³ phÃ²ng Ä‘ang check-in Ä‘á»ƒ Ä‘áº·t dá»‹ch vá»¥.");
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
    dialog.setWindowTitle("Äáº·t dá»‹ch vá»¥ & Menu Ä‘á»“ dÃ¹ng thÃªm");
    dialog.resize(1020, 760);
    dialog.setStyleSheet("QDialog { background: #F1F5F9; }");
    QVBoxLayout *root = new QVBoxLayout(&dialog);
    root->setContentsMargins(22, 18, 22, 18);
    root->setSpacing(12);

    // Header
    QVBoxLayout *hdr = new QVBoxLayout;
    hdr->setSpacing(2);
    QLabel *title = new QLabel("Äáº·t dá»‹ch vá»¥ & Äá»“ dÃ¹ng thÃªm");
    title->setStyleSheet("font-size: 20px; font-weight: 800; color: #0F172A;");
    QLabel *sub = new QLabel("Táº¥t cáº£ phÃ²ng, dá»‹ch vá»¥ vÃ  menu mÃ³n Äƒn/nÆ°á»›c uá»‘ng Ä‘á»u hiá»ƒn thá»‹ sáºµn â€” chá»n NHIá»€U má»¥c cÃ¹ng lÃºc trong má»™t láº§n gá»­i.");
    sub->setStyleSheet("color: #64748B; font-size: 13px;");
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

    // 1. Booking selector â€” ALL checked-in bookings visible directly on screen
    QFrame *bookingBox = new QFrame;
    bookingBox->setStyleSheet("QFrame { background: #18150F; border: 1px solid #725826; border-radius: 14px; }");
    QVBoxLayout *bkl = new QVBoxLayout(bookingBox);
    bkl->setContentsMargins(16, 14, 16, 14);
    bkl->setSpacing(10);
    QLabel *bkTitle = new QLabel("1. Chá»n phÃ²ng Ä‘ang lÆ°u trÃº (cÃ³ thá»ƒ chá»n nhiá»u phÃ²ng)");
    bkTitle->setStyleSheet("font-size: 14px; font-weight: 700; color: #0F172A; border: none; background: transparent;");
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
        bCard->setStyleSheet("QFrame { background: #18150F; border: 1px solid #725826; border-radius: 10px; }");
        QHBoxLayout *bcl = new QHBoxLayout(bCard);
        bcl->setContentsMargins(12, 8, 12, 8);
        QCheckBox *chk = new QCheckBox(
            QString("Booking #%1  â€¢  PhÃ²ng %2 (%3)  â€¢  %4")
                .arg(b[0], b[3] == "0" ? "ChÆ°a xáº¿p" : b[3], b[11], hotelName));
        chk->setCursor(Qt::PointingHandCursor);
        chk->setStyleSheet("QCheckBox { font-weight: 600; color: #0F172A; background: transparent; border: none; }");
        if (i == 0) chk->setChecked(true);
        QObject::connect(chk, &QCheckBox::toggled, bCard, [bCard](bool checked) {
            bCard->setStyleSheet(checked
                ? "QFrame { background: #EEF2FF; border: 2px solid #4F46E5; border-radius: 10px; }"
                : "QFrame { background: #F8FAFC; border: 1px solid #CBD5E1; border-radius: 10px; }");
        });
        if (i == 0)
            bCard->setStyleSheet("QFrame { background: #EEF2FF; border: 2px solid #4F46E5; border-radius: 10px; }");
        bcl->addWidget(chk);
        bkGrid->addWidget(bCard, i / 2, i % 2);
        bookingChecks.append(chk);
    }
    bkl->addLayout(bkGrid);
    bl->addWidget(bookingBox);

    // Track total live summary
    QLabel *footerSummary = new QLabel;
    footerSummary->setStyleSheet("font-size: 13px; font-weight: 700; color: #334155; border: none; background: transparent;");
    QLabel *footerTotal = new QLabel;
    footerTotal->setStyleSheet("font-size: 18px; font-weight: 800; color: #4F46E5; border: none; background: transparent;");

    // 2. Restaurant / Cafe Menu for Äá»“ dÃ¹ng thÃªm (AMENITY)
    const QList<AmenityMenuItem> menuItems = loadAmenityMenu();
    QList<QuantityStepper> amenitySteppers;
    QList<QFrame *> amenityCards;
    QList<QLabel *> amenitySubtotals;

    std::function<void()> updateTotals;

    QFrame *menuBox = new QFrame;
    menuBox->setStyleSheet("QFrame { background: #18150F; border: 1px solid #725826; border-radius: 14px; }");
    QVBoxLayout *ml = new QVBoxLayout(menuBox);
    ml->setContentsMargins(16, 14, 16, 14);
    ml->setSpacing(10);

    QHBoxLayout *menuHeader = new QHBoxLayout;
    QVBoxLayout *mhLeft = new QVBoxLayout;
    mhLeft->setSpacing(2);
    QLabel *menuTitle = new QLabel("Menu Ä‘á»“ dÃ¹ng thÃªm");
    menuTitle->setStyleSheet("font-size: 15px; font-weight: 800; color: #0F172A; border: none; background: transparent;");
    QLabel *menuSub = new QLabel("Thiáº¿t káº¿ dáº¡ng menu quÃ¡n Äƒn: nháº­p trá»±c tiáº¿p sá»‘ lÆ°á»£ng hoáº·c báº¥m dáº¥u - / + cáº¡nh tá»«ng mÃ³n.");
    menuSub->setStyleSheet("font-size: 12px; color: #64748B; border: none; background: transparent;");
    mhLeft->addWidget(menuTitle);
    mhLeft->addWidget(menuSub);
    QPushButton *resetMenuBtn = new QPushButton("Äáº·t láº¡i menu (0)");
    resetMenuBtn->setCursor(Qt::PointingHandCursor);
    resetMenuBtn->setObjectName("SecondaryBtn");
    menuHeader->addLayout(mhLeft);
    menuHeader->addStretch();
    menuHeader->addWidget(resetMenuBtn);
    ml->addLayout(menuHeader);

    // Table header row for menu feel
    QFrame *menuColHeader = new QFrame;
    menuColHeader->setStyleSheet("QFrame { background: #18150F; border: 1px solid #725826; border-radius: 8px; }");
    QHBoxLayout *mchl = new QHBoxLayout(menuColHeader);
    mchl->setContentsMargins(12, 6, 12, 6);
    QLabel *ch1 = new QLabel("MÃ“N / Sáº¢N PHáº¨M");
    QLabel *ch2 = new QLabel("ÄÆ N GIÃ");
    QLabel *ch3 = new QLabel("Sá» LÆ¯á»¢NG (- / NHáº¬P / +)");
    QLabel *ch4 = new QLabel("THÃ€NH TIá»€N");
    for (QLabel *lbl : {ch1, ch2, ch3, ch4})
        lbl->setStyleSheet("font-size: 11px; font-weight: 700; color: #64748B; border: none; background: transparent;");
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
                "font-size: 11px; font-weight: 800; color: #4F46E5;"
                " padding-top: 4px; letter-spacing: 0.5px; border: none; background: transparent;");
            ml->addWidget(catLbl);
        }

        QFrame *rowCard = new QFrame;
        rowCard->setStyleSheet("QFrame { background: #18150F; border: 1px solid #725826; border-radius: 11px; }");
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
                    "background: #18150F; border: 1px solid #725826;"
                    "border-radius: 11px;");
            }
        }

        QVBoxLayout *nameCol = new QVBoxLayout;
        nameCol->setSpacing(2);
        QLabel *nameLbl = new QLabel(item.name);
        nameLbl->setStyleSheet("font-size: 14px; font-weight: 700; color: #0F172A; border: none; background: transparent;");
        QLabel *unitLbl = new QLabel("ÄÆ¡n vá»‹ tÃ­nh: " + item.unit);
        unitLbl->setStyleSheet("font-size: 12px; color: #64748B; border: none; background: transparent;");
        nameCol->addWidget(nameLbl);
        nameCol->addWidget(unitLbl);

        QLabel *priceLbl = new QLabel(formatMoney(QString::number(item.price, 'f', 0)) + " VND");
        priceLbl->setFixedWidth(120);
        priceLbl->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
        priceLbl->setStyleSheet("font-size: 14px; font-weight: 700; color: #334155; border: none; background: transparent;");

        QLabel *subtotalLbl = new QLabel("0 VND");
        subtotalLbl->setFixedWidth(120);
        subtotalLbl->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
        subtotalLbl->setStyleSheet("font-size: 14px; font-weight: 700; color: #94A3B8; border: none; background: transparent;");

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

    QLabel *menuSubtotalBar = new QLabel("Táº¡m tÃ­nh Ä‘á»“ dÃ¹ng thÃªm: 0 mÃ³n â€¢ 0 VND");
    menuSubtotalBar->setAlignment(Qt::AlignRight);
    menuSubtotalBar->setStyleSheet(
        "background: #EEF2FF; color: #3730A3; border-radius: 9px;"
        " padding: 8px 14px; font-size: 13px; font-weight: 700; border: none;");
    ml->addWidget(menuSubtotalBar);
    bl->addWidget(menuBox);

    // 3. Other Services â€” ALL active services displayed directly with multi-select checkboxes + inline stepper
    struct ServiceRowUI {
        QStringList data;
        QString unit;
        QCheckBox *check;
        QFrame *card;
        QLabel *subtotal;
        QLineEdit *noteEdit;
    };
    QList<ServiceRowUI> serviceRows;

    auto unitForService = [](const QString &type) -> QString {
        if (type == "MOTORBIKE" || type == "CAR_RENTAL") return "ngÃ y";
        if (type == "RIDE" || type == "CHAUFFEUR" || type == "SHUTTLE") return "km";
        return "yÃªu cáº§u";
    };

    auto addServiceSection = [&](const QString &sectionTitle, const QList<QStringList> &list) {
        if (list.isEmpty()) return;
        QFrame *box = new QFrame;
        box->setStyleSheet("QFrame { background: #18150F; border: 1px solid #725826; border-radius: 14px; }");
        QVBoxLayout *sl = new QVBoxLayout(box);
        sl->setContentsMargins(16, 14, 16, 14);
        sl->setSpacing(10);
        QLabel *st = new QLabel(sectionTitle);
        st->setStyleSheet("font-size: 14px; font-weight: 700; color: #0F172A; border: none; background: transparent;");
        sl->addWidget(st);

        QGridLayout *sg = new QGridLayout;
        sg->setSpacing(10);
        for (int i = 0; i < list.size(); ++i) {
            const QStringList &svc = list[i];
            const QString unit = unitForService(svc[2]);
            const double price = svc[3].toDouble();

            QFrame *card = new QFrame;
            card->setStyleSheet("QFrame { background: #18150F; border: 1px solid #725826; border-radius: 11px; }");
            QVBoxLayout *cl = new QVBoxLayout(card);
            cl->setContentsMargins(12, 10, 12, 10);
            cl->setSpacing(8);

            QCheckBox *chk = new QCheckBox(svc[1]);
            chk->setCursor(Qt::PointingHandCursor);
            chk->setText("+ " + svc[1]);
            chk->setMinimumHeight(26);
            chk->setStyleSheet(
                "QCheckBox { text-align: left; font-size: 13px; font-weight: 700;"
                " color: #0F172A; background: transparent; border: none;"
                " padding: 2px 0; }"
                "QCheckBox::indicator { width: 0px; height: 0px; }");
            QObject::connect(chk, &QCheckBox::toggled, chk, [chk](bool checked) {
                QString name = chk->text();
                name.remove(QRegularExpression("^[+âœ“] "));
                chk->setText((checked ? "âœ“ " : "+ ") + name);
            });

            QHBoxLayout *priceRow = new QHBoxLayout;
            QLabel *pr = new QLabel(price > 0
                ? formatMoney(svc[3]) + " VND / " + unit
                : "Miá»…n phÃ­ / theo thá»±c táº¿");
            pr->setStyleSheet("font-size: 12px; color: #4F46E5; font-weight: 600; border: none; background: transparent;");
            QLabel *subLbl = new QLabel("");
            subLbl->setStyleSheet("font-size: 12px; color: #15803D; font-weight: 700; border: none; background: transparent;");
            priceRow->addWidget(pr);
            priceRow->addStretch();
            priceRow->addWidget(subLbl);

            QLineEdit *serviceNote = new QLineEdit;
            serviceNote->setPlaceholderText(
                svc[2] == "RESTAURANT"
                    ? "TÃªn mÃ³n, ngÃ y giá», sá»‘ ngÆ°á»i..."
                    : "Ghi chÃº yÃªu cáº§u cho nhÃ¢n viÃªn...");
            serviceNote->setMinimumHeight(34);
            serviceNote->setStyleSheet(
                "QLineEdit { background: #18150F; border: 1px solid #725826;"
                " border-radius: 8px; padding: 6px 10px; color: #B9E6FF; }");

            QObject::connect(chk, &QCheckBox::toggled, card, [&updateTotals](bool) {
                if (updateTotals) updateTotals();
            });

            cl->addWidget(chk);
            cl->addLayout(priceRow);
            cl->addWidget(serviceNote);
            sg->addWidget(card, i / 2, i % 2);
            serviceRows.append({svc, unit, chk, card, subLbl, serviceNote});
        }
        sl->addLayout(sg);
        bl->addWidget(box);
    };

    addServiceSection("3. Dá»‹ch vá»¥ trong khÃ¡ch sáº¡n (chá»n nhiá»u)", hotelServices);
    addServiceSection("4. Dá»‹ch vá»¥ ngoÃ i & PhÆ°Æ¡ng tiá»‡n (chá»n nhiá»u)", outsideServices);

    // Note box
    QFrame *noteBox = new QFrame;
    noteBox->setStyleSheet("QFrame { background: #18150F; border: 1px solid #725826; border-radius: 14px; }");
    QHBoxLayout *nl = new QHBoxLayout(noteBox);
    nl->setContentsMargins(16, 12, 16, 12);
    QLabel *noteLbl = new QLabel("Ghi chÃº thÃªm:");
    noteLbl->setStyleSheet("font-weight: 700; color: #334155; border: none; background: transparent;");
    QLineEdit *noteEdit = new QLineEdit;
    noteEdit->setPlaceholderText("VÃ­ dá»¥: Ã­t Ä‘Ã¡, mang lÃªn lÃºc 19:00, thÃªm khÄƒn...");
    nl->addWidget(noteLbl);
    nl->addWidget(noteEdit, 1);
    bl->addWidget(noteBox);

    scroll->setWidget(body);
    root->addWidget(scroll, 1);

    // Sticky Footer
    QFrame *footer = new QFrame;
    footer->setStyleSheet("QFrame { background: #18150F; border: 1px solid #725826; border-radius: 14px; }");
    QHBoxLayout *fl = new QHBoxLayout(footer);
    fl->setContentsMargins(18, 12, 18, 12);
    QVBoxLayout *fCol = new QVBoxLayout;
    fCol->setSpacing(2);
    fCol->addWidget(footerSummary);
    fCol->addWidget(footerTotal);
    fl->addLayout(fCol);
    fl->addStretch();
    QPushButton *cancelBtn = new QPushButton("ÄÃ³ng");
    cancelBtn->setObjectName("SecondaryBtn");
    cancelBtn->setMinimumHeight(42);
    QPushButton *submitBtn = new QPushButton("Gá»­i táº¥t cáº£ yÃªu cáº§u");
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
                ? "font-size: 14px; font-weight: 800; color: #4F46E5; border: none; background: transparent;"
                : "font-size: 14px; font-weight: 600; color: #94A3B8; border: none; background: transparent;");
            amenityCards[i]->setStyleSheet(q > 0
                ? "QFrame { background: #EEF2FF; border: 2px solid #4F46E5; border-radius: 11px; }"
                : "QFrame { background: #18150F; border: 1px solid #725826; border-radius: 11px; }");
        }
        menuSubtotalBar->setText(QString("Táº¡m tÃ­nh Ä‘á»“ dÃ¹ng thÃªm: %1 mÃ³n  â€¢  %2 VND")
                                     .arg(amenityQty)
                                     .arg(formatMoney(QString::number(amenityTotal, 'f', 0))));

        int svcCount = 0;
        double svcTotal = 0;
        for (const auto &row : serviceRows) {
            const bool checked = row.check->isChecked();
            row.card->setStyleSheet(checked
                ? "QFrame { background: #EEF2FF; border: 2px solid #4F46E5; border-radius: 11px; }"
                : "QFrame { background: #F8FAFC; border: 1px solid #E2E8F0; border-radius: 11px; }");
            if (checked) {
                ++svcCount;
                const double line = row.data[3].toDouble();
                svcTotal += line;
                row.subtotal->setText(line > 0
                    ? formatMoney(QString::number(line, 'f', 0)) + " VND"
                    : "ÄÃ£ chá»n");
            } else {
                row.subtotal->setText("");
            }
        }

        int selectedBookings = 0;
        for (QCheckBox *c : bookingChecks) if (c->isChecked()) ++selectedBookings;
        const double perBooking = amenityTotal + svcTotal;
        const double grand = perBooking * qMax(0, selectedBookings);
        footerSummary->setText(QString("ÄÃ£ chá»n: %1 phÃ²ng  â€¢  %2 mÃ³n Ä‘á»“ dÃ¹ng  â€¢  %3 dá»‹ch vá»¥")
                                   .arg(selectedBookings).arg(amenityQty).arg(svcCount));
        footerTotal->setText("Tá»•ng dá»± kiáº¿n: " + formatMoney(QString::number(grand, 'f', 0)) + " VND");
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
            QMessageBox::information(&dialog, "Dá»‹ch vá»¥", "HÃ£y chá»n Ã­t nháº¥t 1 phÃ²ng Ä‘ang lÆ°u trÃº.");
            return;
        }
        const QString userNote = noteEdit->text().trimmed();
        if (userNote.contains('|')) {
            QMessageBox::warning(&dialog, "Dá»¯ liá»‡u khÃ´ng há»£p lá»‡", "Ghi chÃº khÃ´ng Ä‘Æ°á»£c chá»©a kÃ½ tá»± |.");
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
            QMessageBox::information(&dialog, "Dá»‹ch vá»¥",
                                     "HÃ£y chá»n Ã­t nháº¥t 1 mÃ³n Ä‘á»“ dÃ¹ng thÃªm hoáº·c 1 dá»‹ch vá»¥.");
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
                if (!userNote.isEmpty()) note += " | Ghi chÃº: " + userNote;
                note.replace('|', ';');
                requests.append({QString::number(nextId++), bId, amenityServiceId, currentCustomer,
                                 "0", "0.0", "0",
                                 QString::number(amenityTotal, 'f', 0), "0",
                                 QString::number(amenityQty, 'f', 1), "mÃ³n", note,
                                 QString::number(now)});
                ++createdCount;
            }
            for (const auto &row : serviceRows) {
                if (!row.check->isChecked()) continue;
                const double unitPrice = row.data[3].toDouble();
                const double total = unitPrice;
                QString serviceNote = row.noteEdit->text().trimmed();
                if (!serviceNote.isEmpty())
                    serviceNote = "YÃªu cáº§u: " + serviceNote;
                if (!userNote.isEmpty()) {
                    if (!serviceNote.isEmpty()) serviceNote += " | ";
                    serviceNote += "Ghi chÃº chung: " + userNote;
                }
                requests.append({QString::number(nextId++), bId, row.data[0], currentCustomer,
                                 "0", "0.0", QString::number(unitPrice, 'f', 0),
                                 QString::number(total, 'f', 0), "0",
                                 "1.0", "yÃªu cáº§u", serviceNote,
                                 QString::number(now)});
                ++createdCount;
            }
        }

        saveLines("rentals.txt", requests);
        refreshAll();
        QMessageBox::information(&dialog, "Äáº·t dá»‹ch vá»¥ thÃ nh cÃ´ng",
                                 QString("ÄÃ£ gá»­i %1 yÃªu cáº§u dá»‹ch vá»¥/Ä‘á»“ dÃ¹ng thÃªm.").arg(createdCount));
        dialog.accept();
    });

    updateTotals();
    dialog.exec();
}

void MainWindow::customerCare()
{
    if (currentCustomer.isEmpty()) {
        QMessageBox::information(this, "ChÄƒm sÃ³c khÃ¡ch hÃ ng",
                                 "HÃ£y Ä‘Äƒng nháº­p tÃ i khoáº£n khÃ¡ch hÃ ng trÆ°á»›c.");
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
        bookingChoices.append(QString("Booking #%1 | %2 | PhÃ²ng %3")
                                  .arg(booking[0], hotelName, booking[3]));
    }
    if (bookingChoices.isEmpty()) {
        QMessageBox::information(this, "ChÄƒm sÃ³c khÃ¡ch hÃ ng",
            "TÃ­nh nÄƒng nÃ y chá»‰ dÃ¹ng Ä‘Æ°á»£c khi báº¡n cÃ³ booking Ä‘ang check-in.");
        return;
    }

    QString bookingChoice;
    if (!chooseVisibleCard(this, "Chá»n booking",
                           "Chá»n booking Ä‘ang lÆ°u trÃº:",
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
        QMessageBox::information(this, "ChÄƒm sÃ³c khÃ¡ch hÃ ng",
            "KhÃ¡ch sáº¡n nÃ y chÆ°a cÃ³ tÃ i khoáº£n nhÃ¢n viÃªn lá»… tÃ¢n.");
        return;
    }

    QString action;
    if (!chooseVisibleCard(this, "ChÄƒm sÃ³c khÃ¡ch hÃ ng",
                           "Chá»n cÃ¡ch liÃªn há»‡:",
                           {"Gá»i Ä‘iá»‡n", "Nháº¯n tin"}, action))
        return;
    if (action == "Gá»i Ä‘iá»‡n") {
        QStringList contacts;
        for (const QString &employee : employees)
            contacts.append(employee.section('|', 0, 1).trimmed());
        QMessageBox::information(this, "NhÃ¢n viÃªn lá»… tÃ¢n",
                                 "Sá»‘ Ä‘iá»‡n thoáº¡i nhÃ¢n viÃªn phá»¥ trÃ¡ch:\n\n" +
                                 contacts.join('\n'));
        return;
    }

    QString employeeChoice;
    if (!chooseVisibleCard(this, "Chá»n nhÃ¢n viÃªn",
                           "Chá»n nhÃ¢n viÃªn Ä‘á»ƒ nháº¯n tin:",
                           employees, employeeChoice))
        return;
    const QString employeeUsername = employeeChoice.section('|', 2, 2).trimmed();

    QDialog dialog(this);
    dialog.setWindowTitle("TrÃ² chuyá»‡n vá»›i chÄƒm sÃ³c khÃ¡ch hÃ ng");
    dialog.resize(650, 500);
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    QLabel *heading = new QLabel("Trao Ä‘á»•i vá»›i " + employeeChoice.section('|', 0, 0).trimmed());
    heading->setStyleSheet("font-size: 18px; font-weight: 700; color: #172033;");
    QScrollArea *historyScroll = new QScrollArea;
    historyScroll->setWidgetResizable(true);
    historyScroll->setStyleSheet(
        "background: #18150F; border: 1px solid #725826; border-radius: 12px;");
    QWidget *history = new QWidget;
    history->setStyleSheet("background: #18150F;");
    QVBoxLayout *historyLayout = new QVBoxLayout(history);
    historyLayout->setContentsMargins(14, 14, 14, 14);
    historyLayout->setSpacing(10);
    historyLayout->addStretch();
    historyScroll->setWidget(history);
    QLineEdit *message = new QLineEdit;
    message->setPlaceholderText("Nháº­p tin nháº¯n tiáº¿ng Viá»‡tâ€¦");
    QPushButton *send = new QPushButton("Gá»­i tin nháº¯n");
    QHBoxLayout *composer = new QHBoxLayout;
    composer->addWidget(message, 1);
    composer->addWidget(send);
    QHBoxLayout *quickReplies = new QHBoxLayout;
    for (const QString reply : {"TÃ´i cáº§n há»— trá»£", "ÄÃ£ rÃµ, cáº£m Æ¡n", "TÃ´i cáº§n nhÃ¢n viÃªn Ä‘áº¿n phÃ²ng"}) {
        QPushButton *quick = new QPushButton(reply);
        quick->setStyleSheet(
            "background: #EEF2FF; color: #4454C4; border: none;"
            "border-radius: 14px; padding: 6px 10px;");
        QObject::connect(quick, &QPushButton::clicked, message, [message, reply] {
            message->setText(reply);
        });
        quickReplies->addWidget(quick);
    }
    quickReplies->addStretch();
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
            bubble->setMaximumWidth(430);
            bubble->setStyleSheet(mine
                ? "background: #5668D9; border-radius: 14px;"
                : "background: #EEF2F7; border-radius: 14px;");
            QVBoxLayout *bubbleLayout = new QVBoxLayout(bubble);
            bubbleLayout->setContentsMargins(12, 8, 12, 8);
            bubbleLayout->setSpacing(3);
            QLabel *body = new QLabel(fields[4]);
            body->setWordWrap(true);
            body->setStyleSheet(mine
                ? "color: white; background: transparent;"
                : "color: #26324B; background: transparent;");
            QLabel *meta = new QLabel(fields[3]);
            meta->setStyleSheet(mine
                ? "color: #DDE3FF; background: transparent; font-size: 10px;"
                : "color: #69758B; background: transparent; font-size: 10px;");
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
            QMessageBox::warning(this, "ChÄƒm sÃ³c khÃ¡ch hÃ ng", "KhÃ´ng thá»ƒ lÆ°u tin nháº¯n.");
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
        QString serviceName = "Dá»‹ch vá»¥ #" + request[2];
        for (const QStringList &service : services)
            if (service.size() >= 2 && service[0] == request[2]) {
                serviceName = service[1];
                break;
            }
        choices.append(QString("#%1 | %2 | %3 VND | %4")
                           .arg(request[0], serviceName,
                                formatMoney(request.value(7)),
                                request[8] == "0" ? "Chá» xÃ¡c nháº­n" : "ÄÃ£ xÃ¡c nháº­n"));
    }
    if (choices.isEmpty()) {
        QMessageBox::information(this, "YÃªu cáº§u dá»‹ch vá»¥",
                                 "KhÃ´ng cÃ³ dá»‹ch vá»¥ nÃ o cÃ²n cÃ³ thá»ƒ há»§y.");
        return;
    }
    QString choice;
    if (!chooseVisibleCard(this, "Há»§y dá»‹ch vá»¥",
                           "Chá»n má»™t yÃªu cáº§u cáº§n há»§y:",
                           choices, choice))
        return;
    const QString id = choice.section('|', 0, 0).remove('#').trimmed();
    if (QMessageBox::question(this, "XÃ¡c nháº­n há»§y",
                              "Báº¡n muá»‘n há»§y yÃªu cáº§u dá»‹ch vá»¥ nÃ y?") != QMessageBox::Yes)
        return;
    for (QStringList &request : requests)
        if (request.size() >= 9 && request[0] == id &&
            request[3] == currentCustomer &&
            (request[8] == "0" || request[8] == "1")) {
            request[8] = "3";
            saveLines("rentals.txt", requests);
            refreshAll();
            QMessageBox::information(this, "YÃªu cáº§u dá»‹ch vá»¥", "ÄÃ£ há»§y yÃªu cáº§u dá»‹ch vá»¥.");
            return;
        }
}

void MainWindow::employeeChatInbox()
{
    if (currentEmployee.isEmpty() || currentAdmin) {
        QMessageBox::information(this, "Há»™p thÆ° CSKH",
                                 "HÃ£y Ä‘Äƒng nháº­p báº±ng tÃ i khoáº£n nhÃ¢n viÃªn.");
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
        QMessageBox::information(this, "Há»™p thÆ° CSKH", "ChÆ°a cÃ³ tin nháº¯n khÃ¡ch hÃ ng.");
        return;
    }
    QDialog inboxDialog(this);
    inboxDialog.setWindowTitle("Há»™p thÆ° chÄƒm sÃ³c khÃ¡ch hÃ ng");
    inboxDialog.resize(760, 580);
    inboxDialog.setStyleSheet("QDialog { background: #F1F5F9; }");
    QVBoxLayout *inboxLayout = new QVBoxLayout(&inboxDialog);
    inboxLayout->setContentsMargins(22, 18, 22, 18);
    inboxLayout->setSpacing(12);
    QLabel *inboxTitle = new QLabel("Cuá»™c trÃ² chuyá»‡n vá»›i khÃ¡ch hÃ ng");
    inboxTitle->setStyleSheet("font-size: 20px; font-weight: 800; color: #0F172A;");
    QLabel *inboxSub = new QLabel("Chá»n má»™t cuá»™c trÃ² chuyá»‡n Ä‘á»ƒ xem toÃ n bá»™ tin nháº¯n vÃ  pháº£n há»“i.");
    inboxSub->setStyleSheet("color: #64748B;");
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
            : "QFrame { background: #18150F; border: 1px solid #725826; border-radius: 12px; }");
        QHBoxLayout *cardLayout = new QHBoxLayout(conversationCard);
        cardLayout->setContentsMargins(14, 12, 14, 12);

        QLabel *avatar = new QLabel(customer.left(1).toUpper());
        avatar->setFixedSize(46, 46);
        avatar->setAlignment(Qt::AlignCenter);
        avatar->setStyleSheet(
            "background: #4F46E5; color: white; border-radius: 23px;"
            "font-size: 18px; font-weight: 800;");
        QVBoxLayout *textCol = new QVBoxLayout;
        QLabel *name = new QLabel(customer);
        name->setStyleSheet("font-size: 14px; font-weight: 800; color: #0F172A; background: transparent; border: none;");
        QLabel *latest = new QLabel(latestMessageByCustomer.value(customer));
        latest->setWordWrap(true);
        latest->setStyleSheet("font-size: 12px; color: #64748B; background: transparent; border: none;");
        QLabel *time = new QLabel(latestTimeByCustomer.value(customer));
        time->setStyleSheet("font-size: 11px; color: #94A3B8; background: transparent; border: none;");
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
                "background: #DC2626; color: white; border-radius: 15px;"
                "font-size: 12px; font-weight: 800;");
            cardLayout->addWidget(badge);
        }
        QPushButton *openCard = new QPushButton("Má»Ÿ");
        openCard->setFixedHeight(36);
        openCard->setStyleSheet(
            "QPushButton { background: #4F46E5; color: white; border: none;"
            " border-radius: 8px; padding: 6px 14px; font-weight: 700; }"
            "QPushButton:hover { background: #4338CA; }");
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
    QPushButton *closeInbox = new QPushButton("ÄÃ³ng");
    closeInbox->setObjectName("SecondaryBtn");
    inboxLayout->addWidget(closeInbox, 0, Qt::AlignRight);
    QObject::connect(closeInbox, &QPushButton::clicked, &inboxDialog, &QDialog::reject);
    if (inboxDialog.exec() != QDialog::Accepted || selectedCustomer.isEmpty())
        return;
    const QString customerUsername = selectedCustomer;

    QDialog dialog(this);
    dialog.setWindowTitle("ChÄƒm sÃ³c khÃ¡ch hÃ ng Â· " + customerUsername);
    dialog.resize(650, 500);
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    QLabel *heading = new QLabel("Cuá»™c trÃ² chuyá»‡n vá»›i " + customerUsername);
    heading->setStyleSheet("font-size: 18px; font-weight: 700; color: #172033;");
    QScrollArea *historyScroll = new QScrollArea;
    historyScroll->setWidgetResizable(true);
    historyScroll->setStyleSheet(
        "background: #18150F; border: 1px solid #725826; border-radius: 12px;");
    QWidget *history = new QWidget;
    history->setStyleSheet("background: #18150F;");
    QVBoxLayout *historyLayout = new QVBoxLayout(history);
    historyLayout->setContentsMargins(14, 14, 14, 14);
    historyLayout->setSpacing(10);
    historyLayout->addStretch();
    historyScroll->setWidget(history);
    QLineEdit *message = new QLineEdit;
    message->setPlaceholderText("Nháº­p ná»™i dung tráº£ lá»iâ€¦");
    QPushButton *send = new QPushButton("Gá»­i tráº£ lá»i");
    QHBoxLayout *composer = new QHBoxLayout;
    composer->addWidget(message, 1);
    composer->addWidget(send);
    QHBoxLayout *quickReplies = new QHBoxLayout;
    for (const QString reply : {"ÄÃ£ ghi nháº­n yÃªu cáº§u", "NhÃ¢n viÃªn sáº½ há»— trá»£ ngay", "Xin quÃ½ khÃ¡ch vui lÃ²ng Ä‘á»£i"}) {
        QPushButton *quick = new QPushButton(reply);
        quick->setStyleSheet(
            "background: #EEF2FF; color: #4454C4; border: none;"
            "border-radius: 14px; padding: 6px 10px;");
        QObject::connect(quick, &QPushButton::clicked, message, [message, reply] {
            message->setText(reply);
        });
        quickReplies->addWidget(quick);
    }
    quickReplies->addStretch();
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
            bubble->setMaximumWidth(430);
            bubble->setStyleSheet(mine
                ? "background: #5668D9; border-radius: 14px;"
                : "background: #EEF2F7; border-radius: 14px;");
            QVBoxLayout *bubbleLayout = new QVBoxLayout(bubble);
            bubbleLayout->setContentsMargins(12, 8, 12, 8);
            bubbleLayout->setSpacing(3);
            QLabel *body = new QLabel(fields[4]);
            body->setWordWrap(true);
            body->setStyleSheet(mine
                ? "color: white; background: transparent;"
                : "color: #26324B; background: transparent;");
            QLabel *meta = new QLabel(fields[3]);
            meta->setStyleSheet(mine
                ? "color: #DDE3FF; background: transparent; font-size: 10px;"
                : "color: #69758B; background: transparent; font-size: 10px;");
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
            QMessageBox::warning(this, "Há»™p thÆ° CSKH", "KhÃ´ng thá»ƒ lÆ°u tin nháº¯n.");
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
        QMessageBox::information(this, "TÃ i khoáº£n",
                                 "HÃ£y Ä‘Äƒng nháº­p trÆ°á»›c khi cáº­p nháº­t tÃ i khoáº£n.");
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
            ? QStringList({"admin", "123", "Quáº£n trá»‹ viÃªn", "0900000000"})
            : accounts[0];
    } else {
        for (const QStringList &row : accounts)
            if (row.size() >= 4 && row[0] == username) {
                account = row;
                break;
            }
    }
    if (account.size() < 4) {
        QMessageBox::warning(this, "TÃ i khoáº£n",
                             "KhÃ´ng tÃ¬m tháº¥y há»“ sÆ¡ tÃ i khoáº£n.");
        return;
    }

    QDialog dialog(this);
    dialog.setWindowTitle("Cáº­p nháº­t tÃ i khoáº£n");
    dialog.resize(520, 430);
    dialog.setStyleSheet("QDialog { background: #F1F5F9; }");
    QVBoxLayout *root = new QVBoxLayout(&dialog);
    root->setContentsMargins(24, 20, 24, 20);
    root->setSpacing(14);

    QLabel *title = new QLabel("Cáº­p nháº­t thÃ´ng tin tÃ i khoáº£n");
    title->setStyleSheet("font-size: 20px; font-weight: 800; color: #0F172A;");
    QLabel *subtitle = new QLabel(
        "Cáº­p nháº­t há» tÃªn, sá»‘ Ä‘iá»‡n thoáº¡i vÃ  máº­t kháº©u táº¡i má»™t mÃ n hÃ¬nh.");
    subtitle->setWordWrap(true);
    subtitle->setStyleSheet("color: #64748B;");
    root->addWidget(title);
    root->addWidget(subtitle);

    QFrame *formCard = new QFrame;
    formCard->setStyleSheet(
        "QFrame { background: #18150F; border: 1px solid #725826; border-radius: 14px; }");
    QFormLayout *form = new QFormLayout(formCard);
    form->setContentsMargins(18, 16, 18, 16);
    form->setSpacing(12);

    QLineEdit *nameEdit = new QLineEdit(account[2]);
    nameEdit->setMinimumHeight(38);
    QLineEdit *phoneEdit = new QLineEdit(account[3]);
    phoneEdit->setMinimumHeight(38);
    QLineEdit *oldPasswordEdit = new QLineEdit;
    oldPasswordEdit->setEchoMode(QLineEdit::Password);
    oldPasswordEdit->setPlaceholderText("Nháº­p máº­t kháº©u hiá»‡n táº¡i");
    oldPasswordEdit->setMinimumHeight(38);
    QLineEdit *newPasswordEdit = new QLineEdit;
    newPasswordEdit->setEchoMode(QLineEdit::Password);
    newPasswordEdit->setPlaceholderText("Äá»ƒ trá»‘ng náº¿u khÃ´ng Ä‘á»•i máº­t kháº©u");
    newPasswordEdit->setMinimumHeight(38);
    QLineEdit *confirmPasswordEdit = new QLineEdit;
    confirmPasswordEdit->setEchoMode(QLineEdit::Password);
    confirmPasswordEdit->setPlaceholderText("Nháº­p láº¡i máº­t kháº©u má»›i");
    confirmPasswordEdit->setMinimumHeight(38);

    form->addRow("Há» vÃ  tÃªn:", nameEdit);
    form->addRow("Sá»‘ Ä‘iá»‡n thoáº¡i:", phoneEdit);
    form->addRow("Máº­t kháº©u cÅ©:", oldPasswordEdit);
    form->addRow("Máº­t kháº©u má»›i:", newPasswordEdit);
    form->addRow("XÃ¡c nháº­n máº­t kháº©u:", confirmPasswordEdit);
    root->addWidget(formCard);

    QHBoxLayout *buttons = new QHBoxLayout;
    buttons->addStretch();
    QPushButton *cancel = new QPushButton("Há»§y");
    cancel->setObjectName("SecondaryBtn");
    cancel->setMinimumHeight(40);
    QPushButton *save = new QPushButton("LÆ°u thay Ä‘á»•i");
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
            QMessageBox::warning(&dialog, "TÃ i khoáº£n",
                                 "Há» tÃªn vÃ  sá»‘ Ä‘iá»‡n thoáº¡i khÃ´ng há»£p lá»‡.");
            return;
        }
        if (oldPassword.isEmpty()) {
            QMessageBox::warning(&dialog, "TÃ i khoáº£n",
                                 "Vui lÃ²ng nháº­p máº­t kháº©u cÅ© Ä‘á»ƒ xÃ¡c nháº­n.");
            return;
        }
        if (oldPassword != account[1]) {
            QMessageBox::warning(&dialog, "TÃ i khoáº£n",
                                 "Máº­t kháº©u cÅ© khÃ´ng chÃ­nh xÃ¡c.");
            return;
        }
        if (!newPassword.isEmpty()) {
            if (newPassword.contains('|')) {
                QMessageBox::warning(&dialog, "TÃ i khoáº£n",
                                     "Máº­t kháº©u khÃ´ng há»£p lá»‡.");
                return;
            }
            if (newPassword != confirmPassword) {
                QMessageBox::warning(&dialog, "TÃ i khoáº£n",
                                     "Máº­t kháº©u má»›i vÃ  xÃ¡c nháº­n máº­t kháº©u khÃ´ng khá»›p.");
                return;
            }
        } else if (!confirmPassword.isEmpty()) {
            QMessageBox::warning(&dialog, "TÃ i khoáº£n",
                                 "Vui lÃ²ng nháº­p máº­t kháº©u má»›i.");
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
        QMessageBox::information(&dialog, "TÃ i khoáº£n",
                                 "ÄÃ£ cáº­p nháº­t thÃ´ng tin tÃ i khoáº£n.");
        dialog.accept();
    });

    dialog.exec();
}

void MainWindow::approveServiceRequest()
{
    bool ok = false;
    const int id = QInputDialog::getInt(this, "Dá»‹ch vá»¥", "MÃ£ yÃªu cáº§u:",
                                        1, 1, 1000000, 1, &ok);
    if (!ok)
        return;
    QList<QStringList> rows = readPipeFile("rentals.txt");
    for (QStringList &row : rows)
        if (!row.isEmpty() && row[0] == QString::number(id) && row.size() >= 9) {
            row[8] = "1";
            saveLines("rentals.txt", rows);
            refreshAll();
            QMessageBox::information(this, "Dá»‹ch vá»¥", "ÄÃ£ duyá»‡t yÃªu cáº§u.");
            return;
        }
    QMessageBox::warning(this, "Dá»‹ch vá»¥", "KhÃ´ng tÃ¬m tháº¥y yÃªu cáº§u.");
}

void MainWindow::rejectServiceRequest()
{
    bool ok = false;
    const int id = QInputDialog::getInt(this, "Dá»‹ch vá»¥", "MÃ£ yÃªu cáº§u:",
                                        1, 1, 1000000, 1, &ok);
    if (!ok)
        return;
    QList<QStringList> rows = readPipeFile("rentals.txt");
    for (QStringList &row : rows)
        if (!row.isEmpty() && row[0] == QString::number(id) && row.size() >= 9) {
            row[8] = "2";
            saveLines("rentals.txt", rows);
            refreshAll();
            QMessageBox::information(this, "Dá»‹ch vá»¥", "ÄÃ£ tá»« chá»‘i yÃªu cáº§u.");
            return;
        }
    QMessageBox::warning(this, "Dá»‹ch vá»¥", "KhÃ´ng tÃ¬m tháº¥y yÃªu cáº§u.");
}

void MainWindow::completeServiceRequest()
{
    if (currentEmployee.isEmpty()) {
        QMessageBox::information(this, "Dá»‹ch vá»¥",
                                 "HÃ£y Ä‘Äƒng nháº­p tÃ i khoáº£n nhÃ¢n viÃªn trÆ°á»›c.");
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
            QMessageBox::warning(this, "Dá»‹ch vá»¥",
                                 "Chá»‰ xÃ¡c nháº­n hoÃ n thÃ nh yÃªu cáº§u Ä‘Ã£ Ä‘Æ°á»£c duyá»‡t.");
            return;
        }
        if (QMessageBox::question(this, "HoÃ n thÃ nh dá»‹ch vá»¥",
                                  "XÃ¡c nháº­n Ä‘Ã£ hoÃ n thÃ nh yÃªu cáº§u dá»‹ch vá»¥ nÃ y?")
            != QMessageBox::Yes)
            return;
        request[8] = "4";
        saveLines("rentals.txt", requests);
        refreshAll();
        QMessageBox::information(this, "Dá»‹ch vá»¥",
                                 "ÄÃ£ xÃ¡c nháº­n hoÃ n thÃ nh yÃªu cáº§u #" + id + ".");
        return;
    }
    QMessageBox::warning(this, "Dá»‹ch vá»¥", "KhÃ´ng tÃ¬m tháº¥y yÃªu cáº§u.");
}

void MainWindow::addHotel()
{
    bool ok = false;
    const QString id = QInputDialog::getText(this, "ThÃªm khÃ¡ch sáº¡n", "MÃ£ khÃ¡ch sáº¡n:", QLineEdit::Normal, "", &ok);
    if (!ok || id.trimmed().isEmpty()) return;
    const QString name = QInputDialog::getText(this, "ThÃªm khÃ¡ch sáº¡n", "TÃªn khÃ¡ch sáº¡n:", QLineEdit::Normal, "", &ok);
    if (!ok || name.trimmed().isEmpty()) return;
    const QString address = QInputDialog::getText(this, "ThÃªm khÃ¡ch sáº¡n", "Äá»‹a chá»‰:", QLineEdit::Normal, "", &ok);
    if (!ok) return;
    if (id.contains('|') || name.contains('|') || address.contains('|')) {
        QMessageBox::warning(this, "Dá»¯ liá»‡u khÃ´ng há»£p lá»‡", "ThÃ´ng tin khÃ´ng Ä‘Æ°á»£c chá»©a kÃ½ tá»± |.");
        return;
    }

    QList<QStringList> rows = readPipeFile("hotels.txt");
    for (const QStringList &row : rows)
        if (!row.isEmpty() && row[0] == id.trimmed()) {
            QMessageBox::warning(this, "TrÃ¹ng dá»¯ liá»‡u", "MÃ£ khÃ¡ch sáº¡n Ä‘Ã£ tá»“n táº¡i.");
            return;
        }
    const QString imagePath = chooseAndStoreImage(
        this, "Chá»n áº£nh khÃ¡ch sáº¡n", "hotel_" + id.trimmed());
    if (imagePath.contains('|')) {
        QMessageBox::warning(this, "Dá»¯ liá»‡u khÃ´ng há»£p lá»‡", "ÄÆ°á»ng dáº«n áº£nh khÃ´ng há»£p lá»‡.");
        return;
    }
    rows.append({id.trimmed(), name.trimmed(), address.trimmed(), imagePath});
    saveLines("hotels.txt", rows);
    refreshAll();
}

void MainWindow::addRoom()
{
    bool ok = false;
    const QString numberText = QInputDialog::getText(this, "ThÃªm phÃ²ng", "Sá»‘ phÃ²ng:", QLineEdit::Normal, "", &ok);
    if (!ok || numberText.trimmed().isEmpty()) return;
    const QString hotelId = QInputDialog::getText(this, "ThÃªm phÃ²ng", "MÃ£ khÃ¡ch sáº¡n:", QLineEdit::Normal, "", &ok);
    if (!ok || hotelId.trimmed().isEmpty()) return;
    const QString type = QInputDialog::getText(this, "ThÃªm phÃ²ng", "Loáº¡i phÃ²ng:", QLineEdit::Normal, "", &ok);
    if (!ok || type.trimmed().isEmpty()) return;
    const QString price = QInputDialog::getText(this, "ThÃªm phÃ²ng", "GiÃ¡ má»—i Ä‘Ãªm:", QLineEdit::Normal, "", &ok);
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
        QMessageBox::warning(this, "Dá»¯ liá»‡u khÃ´ng há»£p lá»‡",
                             "KhÃ¡ch sáº¡n pháº£i tá»“n táº¡i, giÃ¡ pháº£i dÆ°Æ¡ng vÃ  thÃ´ng tin khÃ´ng Ä‘Æ°á»£c chá»©a |.");
        return;
    }
    QList<QStringList> rows = readPipeFile("rooms.txt");
    for (const QStringList &room : rows)
        if (room.size() >= 2 && room[0] == numberText.trimmed() &&
            room[1] == hotelId.trimmed()) {
            QMessageBox::warning(this, "TrÃ¹ng dá»¯ liá»‡u", "Sá»‘ phÃ²ng Ä‘Ã£ tá»“n táº¡i táº¡i khÃ¡ch sáº¡n nÃ y.");
            return;
        }
    const QString imagePath = chooseAndStoreImage(
        this, "Chá»n áº£nh phÃ²ng",
        "room_" + hotelId.trimmed() + "_" + numberText.trimmed());
    if (imagePath.contains('|')) {
        QMessageBox::warning(this, "Dá»¯ liá»‡u khÃ´ng há»£p lá»‡", "ÄÆ°á»ng dáº«n áº£nh khÃ´ng há»£p lá»‡.");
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
    const QString username = QInputDialog::getText(this, "ThÃªm khÃ¡ch hÃ ng", "TÃ i khoáº£n:", QLineEdit::Normal, "", &ok);
    if (!ok || username.trimmed().isEmpty()) return;
    const QString password = QInputDialog::getText(this, "ThÃªm khÃ¡ch hÃ ng", "Máº­t kháº©u:", QLineEdit::Normal, "", &ok);
    if (!ok || password.trimmed().isEmpty()) return;
    const QString name = QInputDialog::getText(this, "ThÃªm khÃ¡ch hÃ ng", "Há» tÃªn:", QLineEdit::Normal, "", &ok);
    if (!ok || name.trimmed().isEmpty()) return;
    const QString phone = QInputDialog::getText(this, "ThÃªm khÃ¡ch hÃ ng", "Sá»‘ Ä‘iá»‡n thoáº¡i:", QLineEdit::Normal, "", &ok);
    if (!ok) return;

    QList<QStringList> rows = readPipeFile("customers.txt");
    for (const QStringList &row : rows)
        if (!row.isEmpty() && row[0] == username.trimmed()) {
            QMessageBox::warning(this, "TrÃ¹ng dá»¯ liá»‡u", "TÃ i khoáº£n Ä‘Ã£ tá»“n táº¡i.");
            return;
        }
    for (const QStringList &employee : readPipeFile("employees.txt"))
        if (!employee.isEmpty() && employee[0] == username.trimmed()) {
            QMessageBox::warning(this, "TrÃ¹ng dá»¯ liá»‡u",
                                 "TÃ i khoáº£n Ä‘Ã£ Ä‘Æ°á»£c nhÃ¢n viÃªn sá»­ dá»¥ng.");
            return;
        }
    if (username.contains('|') || password.contains('|') ||
        name.contains('|') || phone.contains('|')) {
        QMessageBox::warning(this, "Dá»¯ liá»‡u khÃ´ng há»£p lá»‡", "ThÃ´ng tin khÃ´ng Ä‘Æ°á»£c chá»©a kÃ½ tá»± |.");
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
        this, "Äáº·t phÃ²ng", "TÃ i khoáº£n khÃ¡ch hÃ ng:",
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
        QMessageBox::warning(this, "KhÃ´ng há»£p lá»‡", "TÃ i khoáº£n khÃ¡ch hÃ ng khÃ´ng tá»“n táº¡i.");
        return;
    }

    const QString hotelId = QInputDialog::getText(
        this, "Äáº·t phÃ²ng", "MÃ£ khÃ¡ch sáº¡n:",
        QLineEdit::Normal, "", &ok);
    if (!ok || hotelId.trimmed().isEmpty())
        return;

    const QString roomNumber = QInputDialog::getText(
        this, "Äáº·t phÃ²ng", "Sá»‘ phÃ²ng:",
        QLineEdit::Normal, "", &ok);
    if (!ok || roomNumber.trimmed().isEmpty())
        return;

    const int nights = QInputDialog::getInt(
        this, "Äáº·t phÃ²ng", "Sá»‘ Ä‘Ãªm:", 1, 1, 365, 1, &ok);
    if (!ok)
        return;

    const QString arrivalDate = QInputDialog::getText(
        this, "Äáº·t phÃ²ng", "NgÃ y nháº­n phÃ²ng (dd/MM/yyyy):",
        QLineEdit::Normal, QDate::currentDate().toString("dd/MM/yyyy"), &ok);
    if (!ok || arrivalDate.trimmed().isEmpty())
        return;
    const QDate parsedArrival = QDate::fromString(arrivalDate.trimmed(), "dd/MM/yyyy");
    if (!parsedArrival.isValid() ||
        parsedArrival.toString("dd/MM/yyyy") != arrivalDate.trimmed() ||
        parsedArrival <= QDate::currentDate()) {
        QMessageBox::warning(this, "KhÃ´ng há»£p lá»‡",
                             "NgÃ y nháº­n phÃ²ng pháº£i lÃ  ngÃ y há»£p lá»‡ trong tÆ°Æ¡ng lai (dd/MM/yyyy).");
        return;
    }
    const QString arrivalTime = QInputDialog::getText(
        this, "Äáº·t phÃ²ng", "Giá» nháº­n phÃ²ng dá»± kiáº¿n (HH:mm):",
        QLineEdit::Normal, "14:00", &ok).trimmed();
    if (!ok)
        return;
    const QTime parsedArrivalTime = QTime::fromString(arrivalTime, "HH:mm");
    if (!parsedArrivalTime.isValid() ||
        parsedArrivalTime.toString("HH:mm") != arrivalTime) {
        QMessageBox::warning(this, "KhÃ´ng há»£p lá»‡",
                             "Giá» nháº­n phÃ²ng pháº£i theo Ä‘á»‹nh dáº¡ng 24 giá» HH:mm.");
        return;
    }
    bool hotelExists = false;
    for (const QStringList &hotel : readPipeFile("hotels.txt"))
        if (!hotel.isEmpty() && hotel[0] == hotelId.trimmed()) hotelExists = true;
    if (!hotelExists || username.contains('|') || hotelId.contains('|') ||
        roomNumber.contains('|')) {
        QMessageBox::warning(this, "KhÃ´ng há»£p lá»‡", "KhÃ¡ch sáº¡n hoáº·c thÃ´ng tin booking khÃ´ng há»£p lá»‡.");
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
        QMessageBox::warning(this, "KhÃ´ng há»£p lá»‡", "KhÃ´ng tÃ¬m tháº¥y phÃ²ng trong khÃ¡ch sáº¡n nÃ y.");
        return;
    }
    if (rooms[roomIndex][4] != "1") {
        QMessageBox::warning(this, "PhÃ²ng Ä‘Ã£ Ä‘Æ°á»£c Ä‘áº·t", "PhÃ²ng nÃ y hiá»‡n khÃ´ng cÃ²n trá»‘ng.");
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
        QMessageBox::warning(this, "Lá»—i dá»¯ liá»‡u", "GiÃ¡ phÃ²ng khÃ´ng há»£p lá»‡.");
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
        this, "Äáº·t phÃ²ng thÃ nh cÃ´ng",
        QString("ÄÃ£ táº¡o booking #%1 cho tÃ i khoáº£n %2.")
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
    const QString name = QInputDialog::getText(this, "Sá»­a khÃ¡ch sáº¡n", "TÃªn:",
                                                QLineEdit::Normal, hotel[1], &ok);
    if (!ok) return;
    const QString address = QInputDialog::getText(this, "Sá»­a khÃ¡ch sáº¡n", "Äá»‹a chá»‰:",
                                                   QLineEdit::Normal, hotel[2], &ok);
    if (!ok) return;
    if (name.trimmed().isEmpty() || address.contains('|')) {
        QMessageBox::warning(this, "Dá»¯ liá»‡u khÃ´ng há»£p lá»‡", "TÃªn/Ä‘á»‹a chá»‰ khÃ´ng há»£p lá»‡.");
        return;
    }
    hotel[1] = name.trimmed();
    hotel[2] = address.trimmed();
    if (QMessageBox::question(this, "áº¢nh khÃ¡ch sáº¡n",
                              "Báº¡n cÃ³ muá»‘n thay Ä‘á»•i áº£nh khÃ¡ch sáº¡n?",
                              QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {
        const QString imagePath = chooseAndStoreImage(
            this, "Chá»n áº£nh khÃ¡ch sáº¡n", "hotel_" + hotel[0]);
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
    QMessageBox::warning(this, "KhÃ´ng thá»ƒ xÃ³a",
                         "KhÃ¡ch sáº¡n cÃ²n phÃ²ng, booking hoáº·c Ä‘Ã¡nh giÃ¡ liÃªn quan.");
    return;
    }
    if (QMessageBox::question(this, "XÃ³a khÃ¡ch sáº¡n", "XÃ¡c nháº­n xÃ³a khÃ¡ch sáº¡n nÃ y?")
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
    const QString type = QInputDialog::getText(this, "Sá»­a phÃ²ng", "Loáº¡i phÃ²ng:",
                                            QLineEdit::Normal, rooms[index][2], &ok);
    if (!ok) return;
    const double price = QInputDialog::getDouble(this, "Sá»­a phÃ²ng", "GiÃ¡ má»—i Ä‘Ãªm:",
                                              rooms[index][3].toDouble(), 0.01,
                                              1000000000, 2, &ok);
    if (!ok) return;
    if (type.trimmed().isEmpty() || type.contains('|')) {
    QMessageBox::warning(this, "Dá»¯ liá»‡u khÃ´ng há»£p lá»‡", "Loáº¡i phÃ²ng khÃ´ng há»£p lá»‡.");
    return;
    }
    rooms[index][2] = type.trimmed();
    rooms[index][3] = QString::number(price, 'f', 2);
    if (QMessageBox::question(this, "áº¢nh phÃ²ng",
                              "Báº¡n cÃ³ muá»‘n thay Ä‘á»•i áº£nh phÃ²ng?",
                              QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {
        const QString imagePath = chooseAndStoreImage(
            this, "Chá»n áº£nh phÃ²ng",
            "room_" + hotelId + "_" + number);
        if (!imagePath.isEmpty()) {
            if (rooms[index].size() < 6)
                rooms[index].append(imagePath);
            else
                rooms[index][5] = imagePath;
        }
    }
    saveLines("rooms.txt", rooms);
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
    QMessageBox::warning(this, "KhÃ´ng thá»ƒ xÃ³a",
                         "PhÃ²ng Ä‘Ã£ Ä‘Æ°á»£c tham chiáº¿u bá»Ÿi booking hoáº·c Ä‘Ã¡nh giÃ¡.");
    return;
    }
    if (QMessageBox::question(this, "XÃ³a phÃ²ng", "XÃ¡c nháº­n xÃ³a phÃ²ng nÃ y?")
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
    const QString password = QInputDialog::getText(this, "Sá»­a khÃ¡ch hÃ ng", "Máº­t kháº©u má»›i:",
                                                    QLineEdit::Password, "", &ok);
    if (!ok) return;
    const QString name = QInputDialog::getText(this, "Sá»­a khÃ¡ch hÃ ng", "Há» tÃªn:",
                                                QLineEdit::Normal, customer[2], &ok);
    if (!ok) return;
    const QString phone = QInputDialog::getText(this, "Sá»­a khÃ¡ch hÃ ng", "Sá»‘ Ä‘iá»‡n thoáº¡i:",
                                                 QLineEdit::Normal, customer[3], &ok);
    if (!ok) return;
    if (password.isEmpty() || name.trimmed().isEmpty() ||
        name.contains('|') || phone.contains('|')) {
        QMessageBox::warning(this, "Dá»¯ liá»‡u khÃ´ng há»£p lá»‡", "ThÃ´ng tin khÃ¡ch hÃ ng khÃ´ng há»£p lá»‡.");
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
    QMessageBox::warning(this, "KhÃ´ng thá»ƒ xÃ³a",
                         "KhÃ¡ch hÃ ng cÃ²n booking, dá»‹ch vá»¥, Ä‘Ã¡nh giÃ¡ hoáº·c cuá»™c trÃ² chuyá»‡n liÃªn quan.");
    return;
    }
    if (QMessageBox::question(this, "XÃ³a khÃ¡ch hÃ ng", "XÃ¡c nháº­n xÃ³a tÃ i khoáº£n nÃ y?")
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
            QMessageBox::warning(this, "KhÃ´ng thá»ƒ sá»­a",
                                 "Chá»‰ sá»­a Ä‘Æ°á»£c booking cÃ²n hiá»‡u lá»±c vÃ  chÆ°a check-in.");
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
            QMessageBox::warning(this, "Lá»—i dá»¯ liá»‡u", "KhÃ´ng tÃ¬m tháº¥y phÃ²ng cá»§a booking.");
            return;
        }
        bool ok = false;
        const int nights = QInputDialog::getInt(this, "Sá»­a booking", "Sá»‘ Ä‘Ãªm:",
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
        QMessageBox::warning(this, "KhÃ´ng thá»ƒ há»§y",
                             "Booking Ä‘Ã£ há»§y hoáº·c Ä‘Ã£ check-in.");
        return;
    }
    if (QMessageBox::question(this, "Há»§y booking", "XÃ¡c nháº­n há»§y booking nÃ y?")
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
        QMessageBox::warning(this, "KhÃ´ng thá»ƒ xÃ³a", "KhÃ´ng thá»ƒ xÃ³a booking Ä‘Ã£ check-in.");
        return;
    }
    if (QMessageBox::question(this, "XÃ³a booking", "XÃ¡c nháº­n xÃ³a booking nÃ y?")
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
        QMessageBox::information(this, "NhÃ¢n viÃªn", "HÃ£y Ä‘Äƒng nháº­p tÃ i khoáº£n nhÃ¢n viÃªn trÆ°á»›c.");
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
            QMessageBox::warning(this, "KhÃ´ng há»£p lá»‡",
                                 "Booking pháº£i cÃ²n hiá»‡u lá»±c, Ä‘Ã£ cÃ³ phÃ²ng vÃ  chÆ°a check-in.");
            return;
        }
        booking[7] = "1";
        booking[9] = QString::number(QDateTime::currentSecsSinceEpoch());
        saveLines("bookings.txt", bookings);
        refreshAll();
        QMessageBox::information(this, "Check-in", "ÄÃ£ xÃ¡c nháº­n check-in.");
        return;
    }
    QMessageBox::warning(this, "KhÃ´ng tÃ¬m tháº¥y", "KhÃ´ng tÃ¬m tháº¥y booking.");
}

void MainWindow::checkOutBooking()
{
    if (currentEmployee.isEmpty()) {
        QMessageBox::information(this, "NhÃ¢n viÃªn", "HÃ£y Ä‘Äƒng nháº­p tÃ i khoáº£n nhÃ¢n viÃªn trÆ°á»›c.");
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
                                 "Chá»‰ check-out booking Ä‘ang lÆ°u trÃº vÃ  Ä‘Ã£ check-in.");
            return;
        }
        QList<QStringList> rooms = readPipeFile("rooms.txt");
        const int actualRoomIndex = findRoomRow(rooms, booking[2], booking[3]);
        if (actualRoomIndex < 0) {
            QMessageBox::warning(this, "Lá»—i dá»¯ liá»‡u", "KhÃ´ng tÃ¬m tháº¥y phÃ²ng cá»§a booking.");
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
                                 "ÄÃ£ check-out vÃ  tráº£ phÃ²ng, nhÆ°ng khÃ´ng thá»ƒ ghi hÃ³a Ä‘Æ¡n.");
            return;
        }
        QMessageBox::information(this, "Check-out",
                                 "ÄÃ£ ghi nháº­n doanh thu, tráº£ phÃ²ng vÃ  xuáº¥t hÃ³a Ä‘Æ¡n.");
        return;
    }
    QMessageBox::warning(this, "KhÃ´ng tÃ¬m tháº¥y", "KhÃ´ng tÃ¬m tháº¥y booking.");
}

void MainWindow::exportInvoice()
{
    if (currentEmployee.isEmpty()) {
        QMessageBox::information(this, "NhÃ¢n viÃªn", "HÃ£y Ä‘Äƒng nháº­p tÃ i khoáº£n nhÃ¢n viÃªn trÆ°á»›c.");
        return;
    }
    const int row = selectedRow(employeeBookingTable);
    if (row < 0) return;
    const QString id = employeeBookingTable->item(row, 0)->text();
    if (!exportInvoiceForBooking(id))
        QMessageBox::warning(this, "KhÃ´ng thá»ƒ xuáº¥t",
                             "Chá»‰ xuáº¥t hÃ³a Ä‘Æ¡n cho booking Ä‘Ã£ check-in vÃ  cÃ³ Ä‘á»§ thÃ´ng tin.");
    else
        QMessageBox::information(this, "HÃ³a Ä‘Æ¡n", "ÄÃ£ xuáº¥t: invoice_" + id + ".txt");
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
    QString checkoutAt = "ChÆ°a check-out";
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
        QMessageBox::information(this, "NhÃ¢n viÃªn", "HÃ£y Ä‘Äƒng nháº­p tÃ i khoáº£n nhÃ¢n viÃªn trÆ°á»›c.");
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
        QMessageBox::information(this, "HÃ ng Ä‘á»£i", "Hiá»‡n khÃ´ng cÃ³ khÃ¡ch Ä‘ang chá».");
        return;
    }

    QDialog dialog(this);
    dialog.setWindowTitle("Danh sÃ¡ch khÃ¡ch hÃ ng chá»");
    dialog.resize(820, 620);
    dialog.setStyleSheet("QDialog { background: #F1F5F9; }");
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    layout->setContentsMargins(22, 18, 22, 18);
    layout->setSpacing(12);
    QLabel *title = new QLabel("YÃªu cáº§u Ä‘ang chá» tiáº¿p nháº­n");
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
            "QFrame { background: #18150F; border: 1px solid #725826; border-radius: 12px; }");
        QVBoxLayout *cardLayout = new QVBoxLayout(card);
        cardLayout->setContentsMargins(14, 12, 14, 12);
        QLabel *customer = new QLabel("KhÃ¡ch: " + row[0]);
        customer->setStyleSheet("font-size: 14px; font-weight: 800;");
        QLabel *hotel = new QLabel("KhÃ¡ch sáº¡n: " + hotelName);
        hotel->setStyleSheet("color: #64748B;");
        QLabel *request = new QLabel("YÃªu cáº§u: " + row[2]);
        request->setWordWrap(true);
        request->setStyleSheet("font-size: 13px;");
        QPushButton *accept = new QPushButton("Tiáº¿p nháº­n & Nháº¯n tin");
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
                       << "\tYÃªu cáº§u hÃ ng Ä‘á»£i: " << requestText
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
    QPushButton *close = new QPushButton("ÄÃ³ng");
    close->setObjectName("SecondaryBtn");
    QObject::connect(close, &QPushButton::clicked, &dialog, &QDialog::reject);
    layout->addWidget(close, 0, Qt::AlignRight);
    dialog.exec();
}

void MainWindow::manageEmployees()
{
    if (!currentAdmin) {
        QMessageBox::warning(this, "PhÃ¢n quyá»n",
                             "Chá»©c nÄƒng nÃ y chá»‰ dÃ nh cho quáº£n trá»‹ viÃªn.");
        return;
    }

    QDialog dialog(this);
    dialog.setWindowTitle("Quáº£n lÃ½ tÃ i khoáº£n nhÃ¢n viÃªn");
    dialog.resize(880, 560);
    dialog.setStyleSheet("QDialog { background: #F1F5F9; }");
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    layout->setContentsMargins(22, 18, 22, 18);
    layout->setSpacing(12);

    QLabel *title = new QLabel("TÃ i khoáº£n nhÃ¢n viÃªn");
    title->setStyleSheet("font-size: 20px; font-weight: 800; color: #0F172A;");
    QLabel *subtitle = new QLabel("Sá»­a há» tÃªn, sá»‘ Ä‘iá»‡n thoáº¡i, máº­t kháº©u hoáº·c xÃ³a tÃ i khoáº£n.");
    subtitle->setStyleSheet("color: #64748B;");
    layout->addWidget(title);
    layout->addWidget(subtitle);

    QTableWidget *table = new QTableWidget;
    table->setColumnCount(5);
    table->setHorizontalHeaderLabels(
        {"TÃ i khoáº£n", "Há» tÃªn", "Sá»‘ Ä‘iá»‡n thoáº¡i", "KhÃ¡ch sáº¡n phá»¥ trÃ¡ch", "Máº­t kháº©u"});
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
            table->setItem(i, 4, new QTableWidgetItem("â€¢â€¢â€¢â€¢â€¢â€¢"));
        }
    };
    reload();

    QHBoxLayout *buttons = new QHBoxLayout;
    QPushButton *edit = new QPushButton("Sá»­a tÃ i khoáº£n");
    edit->setObjectName("SecondaryBtn");
    QPushButton *remove = new QPushButton("XÃ³a tÃ i khoáº£n");
    remove->setObjectName("DangerBtn");
    QPushButton *close = new QPushButton("ÄÃ³ng");
    close->setObjectName("SecondaryBtn");
    buttons->addWidget(edit);
    buttons->addWidget(remove);
    buttons->addStretch();
    buttons->addWidget(close);
    layout->addLayout(buttons);

    QObject::connect(edit, &QPushButton::clicked, &dialog, [&] {
        const int row = table->currentRow();
        if (row < 0) {
            QMessageBox::information(&dialog, "Chá»n nhÃ¢n viÃªn",
                                     "HÃ£y chá»n má»™t tÃ i khoáº£n nhÃ¢n viÃªn.");
            return;
        }
        QList<QStringList> employees = readPipeFile("employees.txt");
        if (row >= employees.size())
            return;
        QStringList &employee = employees[row];
        QDialog editDialog(&dialog);
        editDialog.setWindowTitle("Sá»­a tÃ i khoáº£n nhÃ¢n viÃªn");
        editDialog.resize(520, 470);
        QVBoxLayout *editRoot = new QVBoxLayout(&editDialog);
        editRoot->setContentsMargins(24, 20, 24, 20);
        editRoot->setSpacing(12);
        QLabel *editTitle = new QLabel("Cáº­p nháº­t nhÃ¢n viÃªn");
        editTitle->setStyleSheet("font-size: 18px; font-weight: 800;");
        editRoot->addWidget(editTitle);
        QFrame *editCard = new QFrame;
        editCard->setStyleSheet(
            "QFrame { background: #18150F; border: 1px solid #725826; border-radius: 12px; }");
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
        editForm->addRow("Há» tÃªn:", nameEdit);
        editForm->addRow("Sá»‘ Ä‘iá»‡n thoáº¡i:", phoneEdit);
        editForm->addRow("Máº­t kháº©u:", passwordEdit);
        editForm->addRow("KhÃ¡ch sáº¡n phá»¥ trÃ¡ch:", hotelEdit);
        editRoot->addWidget(editCard);
        QHBoxLayout *editButtons = new QHBoxLayout;
        editButtons->addStretch();
        QPushButton *editCancel = new QPushButton("Há»§y");
        editCancel->setObjectName("SecondaryBtn");
        QPushButton *editSave = new QPushButton("LÆ°u thay Ä‘á»•i");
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
                QMessageBox::warning(&editDialog, "Dá»¯ liá»‡u khÃ´ng há»£p lá»‡",
                                     "HÃ£y nháº­p Ä‘áº§y Ä‘á»§ thÃ´ng tin há»£p lá»‡.");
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
        QMessageBox::information(&dialog, "TÃ i khoáº£n",
                                 "ÄÃ£ cáº­p nháº­t tÃ i khoáº£n nhÃ¢n viÃªn.");
    });

    QObject::connect(remove, &QPushButton::clicked, &dialog, [&] {
        const int row = table->currentRow();
        if (row < 0) {
            QMessageBox::information(&dialog, "Chá»n nhÃ¢n viÃªn",
                                     "HÃ£y chá»n má»™t tÃ i khoáº£n nhÃ¢n viÃªn.");
            return;
        }
        QList<QStringList> employees = readPipeFile("employees.txt");
        if (row >= employees.size())
            return;
        const QString username = employees[row].value(0);
        if (QMessageBox::question(&dialog, "XÃ³a nhÃ¢n viÃªn",
                                  "XÃ¡c nháº­n xÃ³a tÃ i khoáº£n \"" + username + "\"?")
            != QMessageBox::Yes)
            return;

        bool hasReference = false;
        for (const QStringList &chat : readPipeFile("support_chats.txt"))
            if (chat.size() >= 2 && chat[1] == username)
                hasReference = true;
        if (hasReference) {
            QMessageBox::warning(&dialog, "KhÃ´ng thá»ƒ xÃ³a",
                                 "NhÃ¢n viÃªn váº«n cÃ²n cuá»™c trÃ² chuyá»‡n liÃªn quan.");
            return;
        }
        employees.removeAt(row);
        saveLines("employees.txt", employees);
        reload();
        refreshAll();
        QMessageBox::information(&dialog, "TÃ i khoáº£n",
                                 "ÄÃ£ xÃ³a tÃ i khoáº£n nhÃ¢n viÃªn.");
    });
    QObject::connect(close, &QPushButton::clicked, &dialog, &QDialog::accept);
    dialog.exec();
}

void MainWindow::registerEmployee()
{
    if (!currentAdmin) {
        QMessageBox::warning(this, "PhÃ¢n quyá»n",
                             "Chá»‰ quáº£n trá»‹ viÃªn má»›i Ä‘Æ°á»£c táº¡o tÃ i khoáº£n nhÃ¢n viÃªn.");
        return;
    }
    bool ok = false;
    const QString username = QInputDialog::getText(
        this, "Táº¡o tÃ i khoáº£n nhÃ¢n viÃªn", "TÃ i khoáº£n:", QLineEdit::Normal, "", &ok).trimmed();
    if (!ok || username.isEmpty())
        return;
    const QString password = QInputDialog::getText(
        this, "Táº¡o tÃ i khoáº£n nhÃ¢n viÃªn", "Máº­t kháº©u:", QLineEdit::Password, "", &ok);
    if (!ok || password.isEmpty())
        return;
    const QString fullName = QInputDialog::getText(
        this, "Táº¡o tÃ i khoáº£n nhÃ¢n viÃªn", "Há» tÃªn:", QLineEdit::Normal, "", &ok).trimmed();
    if (!ok || fullName.isEmpty())
        return;
    const QString phone = QInputDialog::getText(
        this, "Táº¡o tÃ i khoáº£n nhÃ¢n viÃªn", "Sá»‘ Ä‘iá»‡n thoáº¡i:", QLineEdit::Normal, "", &ok).trimmed();
    if (!ok)
        return;
    QStringList hotelChoices;
    for (const QStringList &hotel : readPipeFile("hotels.txt"))
        if (hotel.size() >= 2)
            hotelChoices.append(hotel[0] + " | " + hotel[1]);
    if (hotelChoices.isEmpty()) {
        QMessageBox::warning(this, "Táº¡o tÃ i khoáº£n nhÃ¢n viÃªn",
                             "ChÆ°a cÃ³ khach san. HÃ£y táº¡o khach san trÆ°á»›c.");
        return;
    }
    QString hotelChoice;
    if (!chooseVisibleCard(this, "Táº¡o tÃ i khoáº£n nhÃ¢n viÃªn",
                           "Chá»n khÃ¡ch sáº¡n phá»¥ trÃ¡ch:",
                           hotelChoices, hotelChoice))
        return;
    const QString hotelId = hotelChoice.section(" | ", 0, 0);
    if (username.contains('|') || password.contains('|') ||
        fullName.contains('|') || phone.contains('|') || username == "admin") {
        QMessageBox::warning(this, "TÃ i khoáº£n khÃ´ng há»£p lá»‡",
                             "ThÃ´ng tin khÃ´ng há»£p lá»‡ hoáº·c tÃ i khoáº£n Ä‘Ã£ Ä‘Æ°á»£c sá»­ dá»¥ng.");
        return;
    }
    for (const QStringList &employee : readPipeFile("employees.txt"))
        if (!employee.isEmpty() && employee[0] == username) {
            QMessageBox::warning(this, "TrÃ¹ng tÃ i khoáº£n", "TÃ i khoáº£n nhÃ¢n viÃªn Ä‘Ã£ tá»“n táº¡i.");
            return;
        }
    for (const QStringList &customer : readPipeFile("customers.txt"))
        if (!customer.isEmpty() && customer[0] == username) {
            QMessageBox::warning(this, "TrÃ¹ng tÃ i khoáº£n", "TÃ i khoáº£n Ä‘Ã£ Ä‘Æ°á»£c khÃ¡ch hÃ ng sá»­ dá»¥ng.");
            return;
        }
    QList<QStringList> employees = readPipeFile("employees.txt");
    employees.append({username, password, fullName, phone, hotelId});
    saveLines("employees.txt", employees);
    QMessageBox::information(this, "Táº¡o tÃ i khoáº£n", "ÄÃ£ táº¡o tÃ i khoáº£n nhÃ¢n viÃªn.");
}

void MainWindow::loginUnified()
{
    const QString username = loginUsernameEdit->text().trimmed();
    const QString password = loginPasswordEdit->text();
    if (username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "ÄÄƒng nháº­p", "Vui lÃ²ng nháº­p Ä‘áº§y Ä‘á»§ tÃ i khoáº£n vÃ  máº­t kháº©u.");
        return;
    }

    int loginRole = 0;
    QString successTitle;
    QStringList adminAccount = readPipeFile("admin.txt").isEmpty()
        ? QStringList({"admin", "123", "Quáº£n trá»‹ viÃªn", "0900000000"})
        : readPipeFile("admin.txt").first();
    if (username == "admin" &&
        password == (adminAccount.size() >= 2 ? adminAccount[1] : "123")) {
        loginRole = 1;
        successTitle = "ÄÄƒng nháº­p quáº£n trá»‹ thÃ nh cÃ´ng.";
    }
    else for (const QStringList &employee : readPipeFile("employees.txt")) {
        if (employee.size() >= 4 && employee[0] == username &&
            employee[0] != "admin" && employee[1] == password) {
            loginRole = 2;
            successTitle = "ÄÄƒng nháº­p nhÃ¢n viÃªn thÃ nh cÃ´ng.";
            break;
        }
    }
    if (loginRole == 0) for (const QStringList &customer : readPipeFile("customers.txt")) {
        if (customer.size() >= 4 && customer[0] == username &&
            customer[1] == password) {
            loginRole = 3;
            successTitle = "ÄÄƒng nháº­p khÃ¡ch hÃ ng thÃ nh cÃ´ng.";
            break;
        }
    }

    if (loginRole == 0) {
        QMessageBox::warning(this, "ÄÄƒng nháº­p", "Sai tÃ i khoáº£n hoáº·c máº­t kháº©u.");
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
        QMessageBox::information(this, "ÄÄƒng nháº­p", successTitle);
    });
}

void MainWindow::loginAdmin()
{
    const QString username = loginUsernameEdit->text().trimmed();
    const QString password = loginPasswordEdit->text();
    QStringList adminAccount = readPipeFile("admin.txt").isEmpty()
        ? QStringList({"admin", "123", "Quáº£n trá»‹ viÃªn", "0900000000"})
        : readPipeFile("admin.txt").first();
    if (username == "admin" &&
        password == (adminAccount.size() >= 2 ? adminAccount[1] : "123")) {
        currentEmployee = username;
        currentAdmin = true;
        currentCustomer.clear();
        refreshAll();
        QMessageBox::information(this, "ÄÄƒng nháº­p", "ÄÄƒng nháº­p quáº£n trá»‹ thÃ nh cÃ´ng.");
        return;
    }
    QMessageBox::warning(this, "ÄÄƒng nháº­p", "Sai tÃ i khoáº£n hoáº·c máº­t kháº©u quáº£n trá»‹.");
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
            QMessageBox::information(this, "ÄÄƒng nháº­p", "ÄÄƒng nháº­p nhÃ¢n viÃªn thÃ nh cÃ´ng.");
            return;
        }
    }
    QMessageBox::warning(this, "ÄÄƒng nháº­p", "Sai tÃ i khoáº£n hoáº·c máº­t kháº©u nhÃ¢n viÃªn.");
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
            QMessageBox::information(this, "ÄÄƒng nháº­p", "ÄÄƒng nháº­p khÃ¡ch hÃ ng thÃ nh cÃ´ng.");
            return;
        }
    }
    QMessageBox::warning(this, "ÄÄƒng nháº­p", "Sai tÃ i khoáº£n hoáº·c máº­t kháº©u khÃ¡ch hÃ ng.");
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
        QMessageBox::warning(this, "ÄÄƒng kÃ½", "Vui lÃ²ng nháº­p tÃ i khoáº£n vÃ  máº­t kháº©u há»£p lá»‡.");
        return;
    }
    QList<QStringList> customers = readPipeFile("customers.txt");
    for (const QStringList &customer : customers)
        if (!customer.isEmpty() && customer[0] == username) {
            QMessageBox::warning(this, "ÄÄƒng kÃ½", "TÃ i khoáº£n Ä‘Ã£ tá»“n táº¡i.");
            return;
        }
    for (const QStringList &employee : readPipeFile("employees.txt"))
        if (!employee.isEmpty() && employee[0] == username) {
            QMessageBox::warning(this, "ÄÄƒng kÃ½",
                                 "TÃ i khoáº£n Ä‘Ã£ Ä‘Æ°á»£c nhÃ¢n viÃªn sá»­ dá»¥ng.");
            return;
        }
    bool ok = false;
    const QString name = QInputDialog::getText(this, "ÄÄƒng kÃ½", "Há» tÃªn:",
                                                QLineEdit::Normal, "", &ok);
    if (!ok) return;
    const QString phone = QInputDialog::getText(this, "ÄÄƒng kÃ½", "Sá»‘ Ä‘iá»‡n thoáº¡i:",
                                                 QLineEdit::Normal, "", &ok);
    if (!ok) return;
    if (name.trimmed().isEmpty() || name.contains('|') || phone.contains('|')) {
        QMessageBox::warning(this, "ÄÄƒng kÃ½", "ThÃ´ng tin cÃ¡ nhÃ¢n khÃ´ng há»£p lá»‡.");
        return;
    }
    customers.append({username, password, name.trimmed(), phone.trimmed()});
    saveLines("customers.txt", customers);
    refreshAll();
    QMessageBox::information(this, "ÄÄƒng kÃ½", "Táº¡o tÃ i khoáº£n thÃ nh cÃ´ng. HÃ£y Ä‘Äƒng nháº­p.");
}

void MainWindow::customerBookRoom()
{
    if (currentCustomer.isEmpty()) {
        QMessageBox::information(this, "Äáº·t phÃ²ng", "HÃ£y Ä‘Äƒng nháº­p tÃ i khoáº£n khÃ¡ch hÃ ng trÆ°á»›c.");
        return;
    }
    if (readPipeFile("hotels.txt").isEmpty()) {
        QMessageBox::information(this, "Äáº·t phÃ²ng", "ChÆ°a cÃ³ khÃ¡ch sáº¡n.");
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
    QMessageBox::information(this, "Äáº·t phÃ²ng",
                             QString("ÄÃ£ Ä‘áº·t %1 phÃ²ng: %2.")
                                 .arg(quantity).arg(selectedNumbers));
}

void MainWindow::customerCancelBooking()
{
    if (currentCustomer.isEmpty()) {
        QMessageBox::information(this, "Há»§y booking", "HÃ£y Ä‘Äƒng nháº­p trÆ°á»›c.");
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
            ? "Loáº¡i " + booking[11] : "PhÃ²ng " + booking[3];
        if (!groups[groupIndex].rooms.contains(roomText))
            groups[groupIndex].rooms.append(roomText);
    }

    if (groups.isEmpty()) {
        QMessageBox::information(this, "Há»§y booking",
                                 "KhÃ´ng cÃ³ booking chÆ°a check-in Ä‘á»ƒ há»§y.");
        return;
    }

    QDialog dialog(this);
    dialog.setWindowTitle("Chá»n booking cáº§n há»§y");
    dialog.resize(760, 560);
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    QLabel *title = new QLabel("Chá»n booking chÆ°a check-in");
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
            QString("MÃ£ booking #%1\nKhÃ¡ch sáº¡n: %2\n%3\nNgÃ y nháº­n: %4")
                .arg(displayId, group.hotelId, group.rooms.join(", "),
                     group.plannedArrival));
        card->setMinimumHeight(96);
        card->setStyleSheet(
            "text-align: left; padding: 12px; background: #18150F;"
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
    QPushButton *closeButton = new QPushButton("ÄÃ³ng");
    layout->addWidget(closeButton, 0, Qt::AlignRight);
    QObject::connect(closeButton, &QPushButton::clicked, &dialog, &QDialog::reject);
    if (dialog.exec() != QDialog::Accepted || targetBatchKey.isEmpty())
        return;

    if (QMessageBox::question(this, "XÃ¡c nháº­n há»§y booking",
                              "Báº¡n cÃ³ xÃ¡c nháº­n há»§y booking Ä‘Ã£ chá»n khÃ´ng?",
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
            QMessageBox::warning(this, "Há»§y booking",
                                 "Chá»‰ há»§y Ä‘Æ°á»£c booking cÃ²n hiá»‡u lá»±c cá»§a báº¡n, chÆ°a check-in.");
            return;
        }
        booking[6] = "0";
        const int roomIndex = findRoomRow(rooms, booking[2], booking[3]);
        if (roomIndex >= 0) rooms[roomIndex][4] = "1";
        ++cancelledCount;
    }
    if (cancelledCount == 0) {
        QMessageBox::warning(this, "Há»§y booking", "KhÃ´ng tÃ¬m tháº¥y booking.");
        return;
    }
    saveLines("bookings.txt", bookings);
    saveLines("rooms.txt", rooms);
    refreshAll();
    QMessageBox::information(this, "Há»§y booking",
                             QString("ÄÃ£ há»§y %1 phÃ²ng trong mÃ£ booking #%2.")
                                 .arg(cancelledCount).arg(displaySelectedId));
}

void MainWindow::customerShowHistory()
{
    if (currentCustomer.isEmpty()) {
        QMessageBox::information(this, "Lá»‹ch sá»­", "HÃ£y Ä‘Äƒng nháº­p trÆ°á»›c.");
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
        const QString status = booking[12] == "1" ? "ÄÃ£ check-out"
                              : booking[6] == "0" ? "ÄÃ£ há»§y"
                              : booking[7] == "1" ? "ÄÃ£ check-in"
                              : booking[3] == "0" ? "ChÆ°a cÃ³ phÃ²ng" : "Chá» check-in";
        bool timestampOk = false;
        const qint64 timestamp = booking[8].toLongLong(&timestampOk);
        const QString bookedAt = timestampOk && timestamp > 0
            ? QDateTime::fromSecsSinceEpoch(timestamp).toString("dd/MM/yyyy HH:mm:ss")
            : "KhÃ´ng cÃ³ dá»¯ liá»‡u";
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
            ? "Loáº¡i " + booking[11] + " (chá» xáº¿p)"
            : "PhÃ²ng " + booking[3];
        if (!groups[groupIndex].rooms.contains(room))
            groups[groupIndex].rooms.append(room);
        if (groups[groupIndex].status != status)
            groups[groupIndex].status = "CÃ³ tráº¡ng thÃ¡i khÃ¡c nhau";
    }
    QStringList history;
    for (const HistoryGroup &group : groups) {
        const QString displayId = group.batchId.contains('|')
            ? group.firstId : group.batchId;
        history.append(QString("#%1 | KS %2 | %3 | Nháº­n %4 | %5 Ä‘Ãªm | %6 VND | Äáº·t lÃºc %7 | %8")
                           .arg(displayId, group.hotelId, group.rooms.join(", "),
                                group.plannedArrival, group.nights,
                                formatMoney(QString::number(group.total, 'f', 0)),
                                group.bookedAt, group.status));
    }
    QMessageBox::information(this, "Lá»‹ch sá»­ Ä‘áº·t phÃ²ng",
                             history.isEmpty() ? "Báº¡n chÆ°a cÃ³ booking." : history.join('\n'));
}

void MainWindow::customerAddReview()
{
    if (currentCustomer.isEmpty()) {
        QMessageBox::information(this, "ÄÃ¡nh giÃ¡", "HÃ£y Ä‘Äƒng nháº­p trÆ°á»›c.");
        return;
    }
    QStringList eligible;
    for (const QStringList &booking : readPipeFile("bookings.txt"))
        if (booking.size() >= 8 && booking[1] == currentCustomer &&
            booking[7] == "1")
            eligible.append(QString("#%1 | KS %2 | PhÃ²ng %3")
                                .arg(booking[0], booking[2], booking[3]));
    if (eligible.isEmpty()) {
        QMessageBox::information(this, "ÄÃ¡nh giÃ¡", "Chá»‰ Ä‘Ã¡nh giÃ¡ Ä‘Æ°á»£c booking Ä‘Ã£ check-in.");
        return;
    }
    QString selected;
    if (!chooseVisibleCard(this, "ÄÃ¡nh giÃ¡",
                           "Chá»n booking cáº§n Ä‘Ã¡nh giÃ¡:",
                           eligible, selected))
        return;
    bool ok = false;
    const QString id = selected.section(" | ", 0, 0).mid(1);
    QString ratingChoice;
    if (!chooseVisibleCard(this, "Chá»n sá»‘ sao",
                           "Cháº¡m vÃ o má»©c Ä‘Ã¡nh giÃ¡:",
                           {"â˜…â˜…â˜…â˜…â˜… - 5 sao", "â˜…â˜…â˜…â˜…â˜† - 4 sao",
                            "â˜…â˜…â˜…â˜†â˜† - 3 sao", "â˜…â˜…â˜†â˜†â˜† - 2 sao",
                            "â˜…â˜†â˜†â˜†â˜† - 1 sao"}, ratingChoice))
        return;
    const int rating = ratingChoice.contains("5 sao") ? 5
                     : ratingChoice.contains("4 sao") ? 4
                     : ratingChoice.contains("3 sao") ? 3
                     : ratingChoice.contains("2 sao") ? 2 : 1;
    const QString comment = QInputDialog::getText(this, "ÄÃ¡nh giÃ¡", "Nháº­n xÃ©t:",
                                                   QLineEdit::Normal, "", &ok);
    if (!ok) return;
    if (comment.contains('|')) {
        QMessageBox::warning(this, "ÄÃ¡nh giÃ¡", "Nháº­n xÃ©t khÃ´ng Ä‘Æ°á»£c chá»©a kÃ½ tá»± |.");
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
    QMessageBox::information(this, "ÄÃ¡nh giÃ¡", "Cáº£m Æ¡n báº¡n Ä‘Ã£ gá»­i Ä‘Ã¡nh giÃ¡.");
}

void MainWindow::customerRestaurantGuide()
{
    if (currentCustomer.isEmpty()) {
        QMessageBox::information(this, "HÃ´m nay Äƒn gÃ¬?",
                                 "HÃ£y Ä‘Äƒng nháº­p tÃ i khoáº£n khÃ¡ch hÃ ng.");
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
            row.size() >= 5 ? row[4].trimmed() : "Gá»£i Ã½",
            ""
        });
    }
    std::sort(restaurants.begin(), restaurants.end(),
              [](const RestaurantItem &a, const RestaurantItem &b) {
                  return a.rating > b.rating;
              });

    QDialog dialog(this);
    dialog.setWindowTitle("HÃ´m nay Äƒn gÃ¬?");
    dialog.resize(980, 700);
    dialog.setStyleSheet("QDialog { background: #15120C; }");
    QVBoxLayout *root = new QVBoxLayout(&dialog);
    root->setContentsMargins(24, 20, 24, 20);
    root->setSpacing(14);

    QLabel *title = new QLabel("HÃ´m nay Äƒn gÃ¬?");
    title->setStyleSheet("font-size: 22px; font-weight: 800; color: #0F172A;");
    QLabel *subtitle = new QLabel(
        "TÃ¬m mÃ³n yÃªu thÃ­ch, xem quÃ¡n Ä‘Æ°á»£c Ä‘Ã¡nh giÃ¡ cao vÃ  má»Ÿ Ä‘Ãºng vá»‹ trÃ­ trÃªn Google Maps.");
    subtitle->setStyleSheet("color: #64748B;");
    root->addWidget(title);
    root->addWidget(subtitle);

    QLineEdit *search = new QLineEdit;
    search->setClearButtonEnabled(true);
    search->setPlaceholderText("TÃ¬m mÃ³n, tÃªn quÃ¡n hoáº·c khu vá»±c...");
    search->setMinimumHeight(44);
    search->setStyleSheet(
        "QLineEdit { background: #18150F; color: #B9E6FF; border: 1px solid #725826;"
        " border-radius: 10px; padding: 8px 14px; font-size: 14px; }"
        "QLineEdit:focus { border: 2px solid #4F46E5; }");
    QHBoxLayout *searchRow = new QHBoxLayout;
    searchRow->addWidget(search, 1);
    root->addLayout(searchRow);

    QHBoxLayout *quickRow = new QHBoxLayout;
    QLabel *quickLabel = new QLabel("Gá»£i Ã½:");
    quickLabel->setStyleSheet("font-weight: 700; color: #475569;");
    quickRow->addWidget(quickLabel);
    for (const QString word : {"MÃ¬ Quáº£ng", "Háº£i sáº£n", "BÃ² nÆ°á»›ng",
                               "MÃ³n Viá»‡t", "BÃ¡nh xÃ¨o", "MÃ³n nháº¹"}) {
        QPushButton *chip = new QPushButton(word);
        chip->setCursor(Qt::PointingHandCursor);
        chip->setStyleSheet(
            "QPushButton { background: #EEF2FF; color: #4338CA;"
            " border: none; border-radius: 14px; padding: 7px 12px;"
            " font-weight: 600; }"
            "QPushButton:hover { background: #4F46E5; color: white; }");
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
            card->setStyleSheet(
                "QFrame { background: white; border: 1px solid #E2E8F0;"
                " border-radius: 14px; }"
                "QFrame:hover { border: 2px solid #4F46E5; }");
            QHBoxLayout *cardLayout = new QHBoxLayout(card);
            cardLayout->setContentsMargins(16, 14, 16, 14);
            cardLayout->setSpacing(14);

            QLabel *rank = new QLabel(QString::number(++shown));
            rank->setFixedSize(44, 44);
            rank->setAlignment(Qt::AlignCenter);
            rank->setStyleSheet(
                "background: #FFF7ED; color: #C2410C;"
                "border-radius: 22px; font-size: 16px; font-weight: 800;");

            QVBoxLayout *info = new QVBoxLayout;
            info->setSpacing(4);
            QLabel *name = new QLabel(item.name);
            name->setStyleSheet(
                "font-size: 16px; font-weight: 800; color: #0F172A;"
                "border: none; background: transparent;");
            QLabel *dishes = new QLabel("MÃ³n gá»£i Ã½: " + item.dishes);
            dishes->setWordWrap(true);
            dishes->setStyleSheet(
                "color: #475569; border: none; background: transparent;");
            QLabel *address = new QLabel("ðŸ“ " + item.address);
            address->setWordWrap(true);
            address->setStyleSheet(
                "color: #64748B; border: none; background: transparent;");
            info->addWidget(name);
            info->addWidget(dishes);
            info->addWidget(address);

            QVBoxLayout *actions = new QVBoxLayout;
            QLabel *rating = new QLabel(
                QString("â­ %1/5").arg(item.rating, 0, 'f', 1));
            rating->setAlignment(Qt::AlignRight);
            rating->setStyleSheet(
                "color: #B45309; font-size: 14px; font-weight: 800;"
                "border: none; background: transparent;");
            QLabel *category = new QLabel(item.category);
            category->setAlignment(Qt::AlignRight);
            category->setStyleSheet(
                "color: #7C3AED; border: none; background: transparent;");
            QPushButton *mapButton = new QPushButton("Má»Ÿ Google Maps");
            mapButton->setCursor(Qt::PointingHandCursor);
            mapButton->setMinimumHeight(38);
            mapButton->setStyleSheet(
                "QPushButton { background: #4285F4; color: white;"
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
                "KhÃ´ng tÃ¬m tháº¥y mÃ³n hoáº·c quÃ¡n phÃ¹ há»£p. HÃ£y thá»­ tá»« khÃ³a khÃ¡c.");
            empty->setAlignment(Qt::AlignCenter);
            empty->setMinimumHeight(180);
            empty->setStyleSheet(
                "color: #A8DFFF; background: #18150F; border: 1px dashed #725826;"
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

    QPushButton *close = new QPushButton("ÄÃ³ng");
    close->setObjectName("SecondaryBtn");
    close->setMinimumHeight(40);
    QObject::connect(close, &QPushButton::clicked, &dialog, &QDialog::accept);
    root->addWidget(close, 0, Qt::AlignRight);
    dialog.exec();
}

void MainWindow::customerJoinQueue()
{
    if (currentCustomer.isEmpty()) {
        QMessageBox::information(this, "HÃ ng Ä‘á»£i", "HÃ£y Ä‘Äƒng nháº­p trÆ°á»›c.");
        return;
    }
    if (readPipeFile("hotels.txt").isEmpty()) {
        QMessageBox::information(this, "HÃ ng Ä‘á»£i", "ChÆ°a cÃ³ khÃ¡ch sáº¡n.");
        return;
    }
    QString hotelId;
    if (!chooseHotelForBooking(this, hotelId, "Chá»n khÃ¡ch sáº¡n vÃ o hÃ ng Ä‘á»£i"))
        return;

    QString hotelName = hotelId;
    for (const QStringList &hotel : readPipeFile("hotels.txt"))
        if (hotel.size() >= 2 && hotel[0] == hotelId) {
            hotelName = hotel[1];
            break;
        }

    QDialog dialog(this);
    dialog.setWindowTitle("YÃªu cáº§u phá»¥c vá»¥");
    dialog.resize(580, 390);
    dialog.setStyleSheet("QDialog { background: #F1F5F9; }");
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    layout->setContentsMargins(24, 20, 24, 20);
    layout->setSpacing(14);
    QLabel *title = new QLabel("Gá»­i yÃªu cáº§u Ä‘áº¿n lá»… tÃ¢n");
    title->setStyleSheet("font-size: 20px; font-weight: 800;");
    QLabel *hotelLabel = new QLabel("KhÃ¡ch sáº¡n: " + hotelName);
    hotelLabel->setStyleSheet("color: #64748B;");
    QFrame *card = new QFrame;
    card->setStyleSheet(
        "QFrame { background: white; border: 1px solid #E2E8F0; border-radius: 12px; }");
    QVBoxLayout *cardLayout = new QVBoxLayout(card);
    cardLayout->setContentsMargins(16, 14, 16, 14);
    QLabel *requestLabel = new QLabel("Ná»™i dung yÃªu cáº§u:");
    requestLabel->setStyleSheet("font-weight: 700;");
    QTextEdit *requestEdit = new QTextEdit;
    requestEdit->setPlaceholderText(
        "VÃ­ dá»¥: cáº§n mang thÃªm khÄƒn, gá»i xe, há»— trá»£ hÃ nh lÃ½, yÃªu cáº§u tÆ° váº¥n...");
    requestEdit->setMaximumHeight(150);
    cardLayout->addWidget(requestLabel);
    cardLayout->addWidget(requestEdit);
    layout->addWidget(title);
    layout->addWidget(hotelLabel);
    layout->addWidget(card);
    QHBoxLayout *buttons = new QHBoxLayout;
    buttons->addStretch();
    QPushButton *cancel = new QPushButton("Há»§y");
    cancel->setObjectName("SecondaryBtn");
    QPushButton *submit = new QPushButton("Gá»­i yÃªu cáº§u");
    buttons->addWidget(cancel);
    buttons->addWidget(submit);
    layout->addLayout(buttons);
    QObject::connect(cancel, &QPushButton::clicked, &dialog, &QDialog::reject);

    QObject::connect(submit, &QPushButton::clicked, &dialog, [&] {
        const QString request = requestEdit->toPlainText().trimmed();
        if (request.isEmpty() || request.contains('|')) {
            QMessageBox::warning(&dialog, "YÃªu cáº§u",
                                 "Vui lÃ²ng nháº­p ná»™i dung yÃªu cáº§u há»£p lá»‡.");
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
        waitingQueue.append(currentCustomer + " táº¡i " + hotelName);
        int hotelPosition = 0;
        for (const QStringList &row : queue)
            if (row.size() >= 5 && row[1] == hotelId && row[4] == "0")
                ++hotelPosition;
        dialog.accept();
        QMessageBox::information(this, "HÃ ng Ä‘á»£i",
                                 QString("ÄÃ£ gá»­i yÃªu cáº§u táº¡i %1.\nVá»‹ trÃ­ hÃ ng Ä‘á»£i: %2")
                                     .arg(hotelName).arg(hotelPosition));
    });
    dialog.exec();
}

