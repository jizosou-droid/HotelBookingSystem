#include "mainwindow.h"

#include <QApplication>
#include <QDateTime>
#include <QDate>
#include <QDialogButtonBox>
#include <QCheckBox>
#include <QDialog>
#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QFont>
#include <QImageReader>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QInputDialog>
#include <QGridLayout>
#include <QFormLayout>
#include <QPainter>
#include <QPainterPath>
#include <QPen>
#include <QMessageBox>
#include <QPushButton>
#include <QLineEdit>
#include <QLocale>
#include <QPixmap>
#include <QScrollArea>
#include <QScrollBar>
#include <QSpinBox>
#include <QTime>
#include <QVBoxLayout>
#include <QTextStream>
#include <QTextEdit>
#include <QTimer>
#include <cmath>

class RevenueChartWidget : public QWidget
{
public:
    explicit RevenueChartWidget(QWidget *parent = nullptr) : QWidget(parent)
    {
        setMinimumHeight(300);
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
        painter.fillRect(rect(), Qt::white);
        const QRectF plot(112, 58, width() - 140, height() - 112);
        if (plot.width() <= 0 || plot.height() <= 0)
            return;

        painter.setPen(QColor("#26324B"));
        painter.setFont(QFont("Sans Serif", 12, QFont::DemiBold));
        painter.drawText(QRectF(20, 6, width() - 40, 24),
                         "Doanh thu phòng và dịch vụ theo tháng");
        painter.setFont(QFont("Sans Serif", 9));
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor("#5668D9"));
        painter.drawEllipse(QRectF(width() - 205, 10, 10, 10));
        painter.setPen(QColor("#69758B"));
        painter.drawText(QRectF(width() - 190, 6, 82, 18),
                         "Doanh thu phòng");
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor("#F5A623"));
        painter.drawEllipse(QRectF(width() - 105, 10, 10, 10));
        painter.setPen(QColor("#69758B"));
        painter.drawText(QRectF(width() - 90, 6, 82, 18),
                         "Dịch vụ");
        const QLocale vietnamese(QLocale::Vietnamese, QLocale::Vietnam);
        painter.setFont(QFont("Sans Serif", 9));
        painter.setPen(QColor("#69758B"));
        painter.drawText(QRectF(20, 29, width() - 40, 20),
                         QString("Tổng doanh thu: %1 VND   |   Công nợ đã check-out: %2 VND   |   Dịch vụ đã thanh toán: %3 VND")
                             .arg(vietnamese.toString(qRound64(totalRevenue)),
                                  vietnamese.toString(qRound64(totalReceivable)),
                                  vietnamese.toString(qRound64(totalPaidService))));

        double maximum = 0;
        for (int i = 0; i < roomRevenue.size(); ++i) {
            const double service = i < serviceRevenue.size() ? serviceRevenue[i] : 0;
            maximum = qMax(maximum, roomRevenue[i] + service);
        }
        if (maximum <= 0)
            maximum = 1;
        const double axisMaximum = qMax(1000000.0, std::ceil(maximum / 1000000.0) * 1000000.0);

        painter.setFont(QFont("Sans Serif", 9));
        for (int tick = 0; tick <= 4; ++tick) {
            const double fraction = tick / 4.0;
            const double y = plot.bottom() - fraction * plot.height();
            painter.setPen(QColor("#E6ECF5"));
            painter.drawLine(QPointF(plot.left(), y), QPointF(plot.right(), y));
            painter.setPen(QColor("#69758B"));
            painter.drawText(QRectF(4, y - 9, 100, 18), Qt::AlignRight | Qt::AlignVCenter,
                             vietnamese.toString(qRound64(axisMaximum * fraction)));
        }

        const int count = qMin(roomRevenue.size(), months.size());
        if (count == 0)
            return;
        const double slot = plot.width() / count;
        const double barWidth = qMin(44.0, slot * 0.58);
        for (int i = 0; i < count; ++i) {
            const double roomValue = roomRevenue[i];
            const double serviceValue = i < serviceRevenue.size() ? serviceRevenue[i] : 0;
            const double roomHeight = roomValue / axisMaximum * plot.height();
            const double serviceHeight = serviceValue / axisMaximum * plot.height();
            const double left = plot.left() + i * slot + (slot - barWidth) / 2;
            painter.setPen(Qt::NoPen);
            painter.setBrush(QColor("#5668D9"));
            if (roomHeight > 0) {
                painter.drawRoundedRect(QRectF(left, plot.bottom() - roomHeight,
                                               barWidth, roomHeight), 5, 5);
            }
            if (serviceValue > 0) {
                painter.setBrush(QColor("#F5A623"));
                painter.setPen(QPen(QColor("#E69500"), 1));
                painter.drawRect(QRectF(left, plot.bottom() - roomHeight - serviceHeight,
                                        barWidth, serviceHeight));
            }
            const double totalHeight = roomHeight + serviceHeight;
            if (totalHeight > 0) {
                painter.setPen(QColor("#26324B"));
                painter.setFont(QFont("Sans Serif", 8, QFont::DemiBold));
                painter.drawText(QRectF(plot.left() + i * slot,
                                        plot.bottom() - totalHeight - 22,
                                        slot, 18),
                                 Qt::AlignHCenter | Qt::AlignVCenter,
                                 vietnamese.toString(qRound64(roomValue + serviceValue)));
            }
            painter.setPen(QColor("#536078"));
            painter.drawText(QRectF(plot.left() + i * slot, plot.bottom() + 8,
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
    dialog.setWindowTitle("Danh sach khach san va anh");
    dialog.resize(820, 620);
    QVBoxLayout *dialogLayout = new QVBoxLayout(&dialog);
    QLabel *title = new QLabel("Khach san");
    QFont titleFont = title->font();
    titleFont.setPointSize(18);
    titleFont.setBold(true);
    title->setFont(titleFont);
    dialogLayout->addWidget(title);

    QScrollArea *scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    QWidget *gallery = new QWidget;
    QGridLayout *grid = new QGridLayout(gallery);
    grid->setContentsMargins(12, 12, 12, 12);
    grid->setHorizontalSpacing(16);
    grid->setVerticalSpacing(16);

    int shown = 0;
    for (const QStringList &hotel : hotels) {
        if (hotel.size() < 3)
            continue;
        QWidget *card = new QWidget;
        card->setMinimumHeight(260);
        card->setStyleSheet("background: white; border: 1px solid #DCE4F0; border-radius: 10px;");
        QVBoxLayout *cardLayout = new QVBoxLayout(card);
        cardLayout->setContentsMargins(10, 10, 10, 10);
        QLabel *image = new QLabel;
        image->setAlignment(Qt::AlignCenter);
        image->setMinimumHeight(180);
        image->setStyleSheet("background: #EEF2F7; border-radius: 8px;");
        if (hotel.size() >= 4) {
            const QString imagePath = resolveImagePath(hotel[3]);
            if (!imagePath.isEmpty())
                image->setPixmap(QPixmap(imagePath).scaled(340, 180,
                                                           Qt::KeepAspectRatio,
                                                           Qt::SmoothTransformation));
        }
        QLabel *name = new QLabel(hotel[0] + " - " + hotel[1]);
        name->setWordWrap(true);
        name->setStyleSheet("font-weight: bold;");
        QLabel *address = new QLabel(hotel[2]);
        address->setWordWrap(true);
        address->setStyleSheet("color: #69758B;");
        cardLayout->addWidget(image);
        cardLayout->addWidget(name);
        cardLayout->addWidget(address);
        grid->addWidget(card, shown / 2, shown % 2);
        ++shown;
    }
    if (shown == 0) {
        QMessageBox::information(parent, "Khách sạn", "Không có dữ liệu khách sạn hợp lệ.");
        return;
    }
    scroll->setWidget(gallery);
    dialogLayout->addWidget(scroll);
    QPushButton *closeButton = new QPushButton("Đóng");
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
    dialog.resize(820, 620);
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    QLabel *title = new QLabel("Phòng tại " + hotelName);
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

    for (int i = 0; i < rooms.size(); ++i) {
        const QStringList &room = rooms[i];
        QWidget *card = new QWidget;
        card->setMinimumHeight(250);
        card->setStyleSheet("background: white; border: 1px solid #DCE4F0; border-radius: 10px;");
        QVBoxLayout *cardLayout = new QVBoxLayout(card);
        cardLayout->setContentsMargins(10, 10, 10, 10);
        QLabel *image = new QLabel;
        image->setAlignment(Qt::AlignCenter);
        image->setMinimumHeight(170);
        image->setStyleSheet("background: #EEF2F7; border-radius: 8px;");
        if (room.size() >= 6) {
            const QString imagePath = resolveImagePath(room[5]);
            if (!imagePath.isEmpty())
                image->setPixmap(QPixmap(imagePath).scaled(340, 170,
                                                           Qt::KeepAspectRatio,
                                                           Qt::SmoothTransformation));
        }
        QLabel *info = new QLabel(QString("Phòng %1 | %2").arg(room[0], room[2]));
        info->setWordWrap(true);
        info->setStyleSheet("font-weight: bold;");
        QLabel *price = new QLabel(formatMoney(room[3]) + " VND/đêm");
        price->setStyleSheet("color: #69758B;");
        QLabel *status = new QLabel(room[4] == "1" ? "Trạng thái: Trống"
                                                   : "Trạng thái: Đã đặt");
        status->setStyleSheet(room[4] == "1" ? "color: #218838;"
                                             : "color: #B42318;");
        cardLayout->addWidget(image);
        cardLayout->addWidget(info);
        cardLayout->addWidget(price);
        cardLayout->addWidget(status);
        grid->addWidget(card, i / 2, i % 2);
    }
    scroll->setWidget(gallery);
    layout->addWidget(scroll);
    QPushButton *closeButton = new QPushButton("Đóng");
    layout->addWidget(closeButton, 0, Qt::AlignRight);
    QObject::connect(closeButton, &QPushButton::clicked, &dialog, &QDialog::accept);
    dialog.exec();
}

static void chooseHotelForRooms(QWidget *parent)
{
    const QList<QStringList> hotels = readPipeFile("hotels.txt");
    QStringList choices;
    for (const QStringList &hotel : hotels)
        if (hotel.size() >= 3)
            choices.append(hotel[0] + " | " + hotel[1] + " | " + hotel[2]);
    if (choices.isEmpty()) {
        QMessageBox::information(parent, "Khách sạn", "Chưa có khách sạn.");
        return;
    }

    QDialog dialog(parent);
    dialog.setWindowTitle("Chon khach san");
    dialog.resize(720, 520);
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    QLabel *title = new QLabel("Chọn khách sạn để xem phòng");
    QFont titleFont = title->font();
    titleFont.setPointSize(18);
    titleFont.setBold(true);
    title->setFont(titleFont);
    layout->addWidget(title);
    QScrollArea *scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    QWidget *list = new QWidget;
    QVBoxLayout *listLayout = new QVBoxLayout(list);
    listLayout->setContentsMargins(8, 8, 8, 8);
    listLayout->setSpacing(10);

    for (const QStringList &hotel : hotels) {
        if (hotel.size() < 3)
            continue;
        QPushButton *button = new QPushButton(
            hotel[0] + "\n" + hotel[1] + "\n" + hotel[2]);
        button->setMinimumHeight(72);
        button->setStyleSheet("text-align: left; padding: 12px;");
        const QString hotelId = hotel[0];
        QObject::connect(button, &QPushButton::clicked, &dialog, [&dialog, parent, hotelId] {
            dialog.accept();
            showRoomsGalleryForHotel(parent, hotelId);
        });
        listLayout->addWidget(button);
    }
    listLayout->addStretch();
    scroll->setWidget(list);
    layout->addWidget(scroll);
    QPushButton *closeButton = new QPushButton("Đóng");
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
    dialog.resize(820, 620);
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    QLabel *title = new QLabel(dialogTitleText);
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
    for (const QStringList &hotel : hotels) {
        if (hotel.size() < 3)
            continue;
        QWidget *card = new QWidget;
        card->setMinimumHeight(310);
        card->setStyleSheet("background: white; border: 1px solid #DCE4F0; border-radius: 10px;");
        QVBoxLayout *cardLayout = new QVBoxLayout(card);
        cardLayout->setContentsMargins(12, 12, 12, 12);
        cardLayout->setSpacing(8);
        QLabel *image = new QLabel;
        image->setAlignment(Qt::AlignCenter);
        image->setMinimumHeight(180);
        image->setMaximumHeight(180);
        image->setStyleSheet("background: #EEF2F7; border-radius: 8px;");
        if (hotel.size() >= 4) {
            const QString imagePath = resolveImagePath(hotel[3]);
            if (!imagePath.isEmpty())
                image->setPixmap(QPixmap(imagePath).scaled(340, 180,
                                                           Qt::KeepAspectRatio,
                                                           Qt::SmoothTransformation));
        }
        QLabel *name = new QLabel(hotel[0] + "\n" + hotel[1]);
        name->setWordWrap(true);
        name->setStyleSheet("font-weight: bold;");
        QLabel *address = new QLabel(hotel[2]);
        address->setWordWrap(true);
        cardLayout->addWidget(image);
        cardLayout->addWidget(name);
        cardLayout->addWidget(address);
        QPushButton *selectButton = new QPushButton("Chọn khách sạn");
        selectButton->setMinimumHeight(36);
        cardLayout->addWidget(selectButton);

        const QString hotelId = hotel[0];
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
    layout->addWidget(scroll);
    QPushButton *closeButton = new QPushButton("Đóng");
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
        card->setStyleSheet("text-align: left; padding: 10px; background: white;");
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

static bool chooseAvailableRoomsForBooking(QWidget *parent, const QString &hotelId,
                                           int quantity,
                                           QList<QStringList> &selectedRooms)
{
    selectedRooms.clear();
    QList<QStringList> availableRooms;
    for (const QStringList &room : readPipeFile("rooms.txt"))
        if (room.size() >= 5 && room[1] == hotelId && room[4] == "1")
            availableRooms.append(room);
    if (availableRooms.isEmpty()) {
        QMessageBox::information(parent, "Đặt phòng",
                                 "Khách sạn hiện không còn phòng trống.");
        return false;
    }
    if (quantity > availableRooms.size()) {
        QMessageBox::warning(parent, "Đặt phòng",
                             "Số phòng trống không đủ để đặt số lượng này.");
        return false;
    }

    for (int choiceIndex = 0; choiceIndex < quantity; ++choiceIndex) {
        QString selectedRoomNumber;
        QDialog dialog(parent);
        dialog.setWindowTitle("Chọn phòng");
        dialog.resize(820, 620);
        QVBoxLayout *layout = new QVBoxLayout(&dialog);
        QLabel *title = new QLabel(
            QString("Chọn phòng %1/%2").arg(choiceIndex + 1).arg(quantity));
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
        for (const QStringList &room : availableRooms) {
            bool alreadySelected = false;
            for (const QStringList &selected : selectedRooms)
                if (selected[0] == room[0])
                    alreadySelected = true;
            if (alreadySelected)
                continue;

            QWidget *card = new QWidget;
            card->setMinimumHeight(330);
            card->setStyleSheet("background: white; border: 1px solid #DCE4F0; border-radius: 10px;");
            QVBoxLayout *cardLayout = new QVBoxLayout(card);
            cardLayout->setContentsMargins(12, 12, 12, 12);
            cardLayout->setSpacing(6);
            QLabel *image = new QLabel;
            image->setAlignment(Qt::AlignCenter);
            image->setMinimumHeight(180);
            image->setMaximumHeight(180);
            image->setStyleSheet("background: #EEF2F7; border-radius: 8px;");
            if (room.size() >= 6) {
                const QString resolved = resolveImagePath(room[5]);
                if (!resolved.isEmpty())
                    image->setPixmap(QPixmap(resolved).scaled(340, 180,
                                                               Qt::KeepAspectRatio,
                                                               Qt::SmoothTransformation));
            }
            QLabel *roomLabel = new QLabel("Phòng " + room[0]);
            roomLabel->setStyleSheet("font-size: 16px; font-weight: bold;");
            QLabel *typeLabel = new QLabel("Loại: " + room[2]);
            QLabel *priceLabel = new QLabel(formatMoney(room[3]) + " VND/đêm");
            QLabel *statusLabel = new QLabel("Hiệu lực: Còn phòng");
            statusLabel->setStyleSheet("color: #218838; font-weight: bold;");
            cardLayout->addWidget(image);
            cardLayout->addWidget(roomLabel);
            cardLayout->addWidget(typeLabel);
            cardLayout->addWidget(priceLabel);
            cardLayout->addWidget(statusLabel);
            QPushButton *selectButton = new QPushButton("Chọn phòng " + room[0]);
            selectButton->setMinimumHeight(36);
            cardLayout->addWidget(selectButton);

            const QString roomNumber = room[0];
            QObject::connect(selectButton, &QPushButton::clicked, &dialog,
                             [&dialog, &selectedRoomNumber, roomNumber] {
                selectedRoomNumber = roomNumber;
                dialog.accept();
            });
            grid->addWidget(card, shown / 2, shown % 2);
            ++shown;
        }
        if (shown == 0) {
            QMessageBox::warning(parent, "Đặt phòng",
                                 "Không còn đủ phòng trống để hoàn tất lựa chọn.");
            return false;
        }
        scroll->setWidget(gallery);
        layout->addWidget(scroll);
        QPushButton *closeButton = new QPushButton("Hủy");
        layout->addWidget(closeButton, 0, Qt::AlignRight);
        QObject::connect(closeButton, &QPushButton::clicked, &dialog, &QDialog::reject);
        if (dialog.exec() != QDialog::Accepted || selectedRoomNumber.isEmpty())
            return false;
        for (const QStringList &room : availableRooms)
            if (room[0] == selectedRoomNumber) {
                selectedRooms.append(room);
                break;
            }
    }
    return true;
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      sidebar(nullptr),
      loginUsernameEdit(nullptr),
      loginPasswordEdit(nullptr),
      customerPortalButton(nullptr),
      logoutButton(nullptr),
      refreshButton(nullptr),
      employeeRegisterButton(nullptr),
      employeeInboxButton(nullptr),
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
    resize(1180, 720);
    setMinimumSize(980, 620);
    setWindowTitle("Hotel Management");

    QWidget *central = new QWidget(this);
    QHBoxLayout *mainLayout = new QHBoxLayout(central);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    stack = new QStackedWidget;
    sidebar = createSidebar();
    mainLayout->addWidget(sidebar);
    stack->addWidget(createLoginPage());
    stack->addWidget(createDashboard());
    stack->addWidget(createTablePage("Khách sạn",
                                     {"Mã KS", "Tên khách sạn", "Địa chỉ", "Ảnh"},
                                     &hotelTable, true));
    stack->addWidget(createTablePage("Phòng",
                                     {"Số phòng", "Mã KS", "Loại phòng", "Giá / đêm", "Trạng thái", "Ảnh"},
                                     &roomTable, true));
    stack->addWidget(createTablePage("Khách hàng",
                                     {"Tài khoản", "Họ tên", "Số điện thoại"},
                                     &customerTable, true));
    stack->addWidget(createTablePage("Đặt phòng",
                                     {"ID", "Tài khoản", "Mã KS", "Số phòng", "Số đêm",
                                      "Tổng tiền", "Ngày nhận", "Giờ nhận dự kiến",
                                      "Trạng thái",
                                      "Thời gian check-in", "Thời gian check-out"},
                                     &bookingTable, true));
    stack->addWidget(createTablePage("Đánh giá",
                                     {"Tài khoản", "Mã KS", "Số phòng", "Số sao", "Nhận xét"},
                                     &reviewTable, false));
    QWidget *customerPage = new QWidget;
    QVBoxLayout *customerLayout = new QVBoxLayout(customerPage);
    customerLayout->setContentsMargins(28, 24, 28, 24);
    customerLayout->setSpacing(14);
    QLabel *customerTitle = new QLabel("Khu vực khách hàng");
    QFont customerTitleFont = customerTitle->font();
    customerTitleFont.setPointSize(22);
    customerTitleFont.setBold(true);
    customerTitle->setFont(customerTitleFont);
    customerSessionLabel = new QLabel("Chưa đăng nhập");
    customerLayout->addWidget(customerTitle);
    customerLayout->addWidget(customerSessionLabel);

    auto addCustomerAction = [customerLayout](const QString &text) {
        QPushButton *button = new QPushButton(text);
        button->setMinimumHeight(42);
        button->setCursor(Qt::PointingHandCursor);
        button->setStyleSheet(
            "text-align: left; padding: 10px 16px;"
            "background: white; border: 1px solid #DCE4F0;"
            "border-radius: 10px; color: #26324B;");
        customerLayout->addWidget(button);
        return button;
    };
    QPushButton *browseHotels = addCustomerAction("Xem khách sạn");
    QPushButton *browseRooms = addCustomerAction("Xem phòng khách sạn");
    QPushButton *bookRoom = addCustomerAction("Đặt phòng");
    QPushButton *cancelOwnBooking = addCustomerAction("Hủy booking của tôi");
    QPushButton *bookingHistory = addCustomerAction("Lịch sử đặt phòng");
    QPushButton *reviewRoom = addCustomerAction("Đánh giá phòng đã check-in");
    QPushButton *requestService = addCustomerAction("Đặt dịch vụ");
    QPushButton *myServiceRequests = addCustomerAction("Yêu cầu dịch vụ của tôi");
    QPushButton *customerCareButton = addCustomerAction("Chăm sóc khách hàng");
    QPushButton *updateAccountButton = addCustomerAction("Cập nhật tài khoản");
    QPushButton *joinQueue = addCustomerAction("Vào hàng đợi khách sạn");
    customerLayout->addStretch();
    connect(browseHotels, &QPushButton::clicked, this, [this] {
        showHotelsGallery(this);
    });
    connect(browseRooms, &QPushButton::clicked, this, [this] {
        chooseHotelForRooms(this);
    });
    connect(bookRoom, &QPushButton::clicked, this, &MainWindow::customerBookRoom);
    connect(cancelOwnBooking, &QPushButton::clicked, this, &MainWindow::customerCancelBooking);
    connect(bookingHistory, &QPushButton::clicked, this, &MainWindow::customerShowHistory);
    connect(reviewRoom, &QPushButton::clicked, this, &MainWindow::customerAddReview);
    connect(requestService, &QPushButton::clicked, this, &MainWindow::customerRequestService);
    connect(myServiceRequests, &QPushButton::clicked, this, &MainWindow::customerCancelService);
    connect(customerCareButton, &QPushButton::clicked, this, &MainWindow::customerCare);
    connect(updateAccountButton, &QPushButton::clicked, this, &MainWindow::updateOwnAccount);
    connect(joinQueue, &QPushButton::clicked, this, &MainWindow::customerJoinQueue);
    stack->addWidget(customerPage);

    QWidget *employeePage = new QWidget;
    QVBoxLayout *employeeLayout = new QVBoxLayout(employeePage);
    employeeLayout->setContentsMargins(28, 24, 28, 24);
    employeeLayout->setSpacing(14);
    QLabel *employeeTitle = new QLabel("Khu vực nhân viên");
    QFont employeeTitleFont = employeeTitle->font();
    employeeTitleFont.setPointSize(22);
    employeeTitleFont.setBold(true);
    employeeTitle->setFont(employeeTitleFont);
    employeeSessionLabel = new QLabel("Chưa đăng nhập");
    employeeRegisterButton = new QPushButton("Tạo tài khoản nhân viên");
    employeeLayout->addWidget(employeeTitle);
    employeeLayout->addWidget(employeeSessionLabel);
    employeeLayout->addWidget(employeeRegisterButton);
    QHBoxLayout *employeeActions = new QHBoxLayout;
    auto addEmployeeAction = [employeeActions](const QString &text) {
        QPushButton *button = new QPushButton(text);
        button->setMinimumHeight(40);
        employeeActions->addWidget(button);
        return button;
    };
    QPushButton *employeeCheckIn = addEmployeeAction("Check-in");
    QPushButton *employeeCheckOut = addEmployeeAction("Check-out");
    QPushButton *employeeInvoice = addEmployeeAction("Xuất hóa đơn");
    QPushButton *employeeQueue = addEmployeeAction("Phục vụ hàng đợi");
    QPushButton *approveService = addEmployeeAction("Duyệt dịch vụ");
    QPushButton *rejectService = addEmployeeAction("Từ chối dịch vụ");
    QPushButton *completeService = addEmployeeAction("Xác nhận hoàn thành");
    employeeInboxButton = addEmployeeAction("Hộp thư CSKH");
    QPushButton *employeeAccount = addEmployeeAction("Cập nhật tài khoản");
    employeeLayout->addLayout(employeeActions);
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
    employeeBookingTable->verticalHeader()->setDefaultSectionSize(44);
    employeeLayout->addWidget(employeeBookingTable, 1);
    QLabel *employeeServiceTitle = new QLabel("Yêu cầu dịch vụ cần phục vụ");
    QFont employeeServiceTitleFont = employeeServiceTitle->font();
    employeeServiceTitleFont.setBold(true);
    employeeServiceTitleFont.setPointSize(14);
    employeeServiceTitle->setFont(employeeServiceTitleFont);
    employeeLayout->addWidget(employeeServiceTitle);
    employeeServiceTable = new QTableWidget;
    employeeServiceTable->setColumnCount(11);
    employeeServiceTable->setHorizontalHeaderLabels(
        {"Mã YC", "Booking", "Khách hàng", "Mã KS", "Dịch vụ",
         "Số lượng", "Đơn vị", "Tổng tiền", "Ghi chú", "Trạng thái",
         "Thời gian đặt"});
    employeeServiceTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    employeeServiceTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    employeeServiceTable->setAlternatingRowColors(true);
    employeeServiceTable->verticalHeader()->setVisible(false);
    employeeServiceTable->horizontalHeader()->setStretchLastSection(true);
    employeeServiceTable->horizontalHeader()->setMinimumHeight(42);
    employeeServiceTable->verticalHeader()->setDefaultSectionSize(44);
    employeeLayout->addWidget(employeeServiceTable, 1);
    connect(employeeRegisterButton, &QPushButton::clicked,
            this, &MainWindow::registerEmployee);
    connect(employeeCheckIn, &QPushButton::clicked, this, &MainWindow::checkInBooking);
    connect(employeeCheckOut, &QPushButton::clicked, this, &MainWindow::checkOutBooking);
    connect(employeeInvoice, &QPushButton::clicked, this, &MainWindow::exportInvoice);
    connect(employeeQueue, &QPushButton::clicked, this, &MainWindow::serveNextCustomer);
    connect(approveService, &QPushButton::clicked,
            this, &MainWindow::approveServiceRequest);
    connect(rejectService, &QPushButton::clicked,
            this, &MainWindow::rejectServiceRequest);
    connect(completeService, &QPushButton::clicked,
            this, &MainWindow::completeServiceRequest);
    connect(employeeInboxButton, &QPushButton::clicked,
            this, &MainWindow::employeeChatInbox);
    connect(employeeAccount, &QPushButton::clicked,
            this, &MainWindow::updateOwnAccount);
    stack->addWidget(employeePage);
    stack->addWidget(createTablePage("Dịch vụ",
                                     {"Mã DV", "Tên dịch vụ", "Loại", "Đơn giá", "Trạng thái"},
                                     &serviceTable, true));

    mainLayout->addWidget(stack, 1);
    setCentralWidget(central);

    setStyleSheet(R"(
        QMainWindow, QWidget { background: #F4F7FB; color: #172033; font-family: Segoe UI; }
        #Sidebar { background: #172033; }
        #Sidebar QLabel { color: white; background: transparent; }
        #Sidebar QPushButton {
            color: #C8D1E6; background: transparent; border: none;
            text-align: left; padding: 12px 18px; border-radius: 8px;
        }
        #Sidebar QPushButton:hover { background: #26324B; color: white; }
        QLineEdit { background: white; border: 1px solid #DCE4F0; border-radius: 8px; padding: 8px 12px; }
        QTableWidget { background: white; border: none; gridline-color: #EEF2F7; }
        QHeaderView::section {
            background: #F8FAFD; color: #69758B; border: none;
            border-bottom: 1px solid #E6ECF5; padding: 10px;
        }
        QPushButton {
            background: #5668D9; color: white; border: none;
            border-radius: 8px; padding: 8px 14px; font-weight: 600;
        }
        QPushButton:hover { background: #4454C4; }
        QPushButton:pressed { background: #3545A6; }
        QDialog { background: #F4F7FB; }
        QScrollBar:vertical {
            background: #F4F7FB; width: 10px; margin: 0;
        }
        QScrollBar::handle:vertical {
            background: #C8D1E6; min-height: 24px; border-radius: 5px;
        }
        QTableWidget::item { padding: 8px; }
        QTableWidget::item:selected { background: #E9EDFF; color: #26324B; }
    )");

    refreshAll();
    updateAccessControl();
}

QWidget *MainWindow::createSidebar()
{
    QWidget *sidebar = new QWidget;
    sidebar->setObjectName("Sidebar");
    sidebar->setFixedWidth(220);
    QVBoxLayout *layout = new QVBoxLayout(sidebar);
    layout->setContentsMargins(18, 24, 18, 18);
    layout->setSpacing(6);

    QLabel *logo = new QLabel("HOTEL\nMANAGEMENT");
    QFont logoFont = logo->font();
    logoFont.setPointSize(16);
    logoFont.setBold(true);
    logo->setFont(logoFont);
    logo->setMinimumHeight(72);
    layout->addWidget(logo);

    auto addNav = [layout](const QString &text) {
        QPushButton *button = new QPushButton(text);
        button->setMinimumHeight(44);
        layout->addWidget(button);
        return button;
    };

    QPushButton *dashboard = addNav("  ◉  Tổng quan");
    QPushButton *hotels = addNav("  ▣  Khách sạn");
    QPushButton *rooms = addNav("  ▤  Phòng");
    QPushButton *customers = addNav("  ♙  Khách hàng");
    QPushButton *bookings = addNav("  ✓  Đặt phòng");
    QPushButton *reviews = addNav("  ☆  Đánh giá");
    QPushButton *services = addNav("  ✦  Dịch vụ");
    QPushButton *employeePortal = addNav("  ♧  Khu vực nhân viên");
    QPushButton *serveQueue = addNav("  ⇥  Phục vụ hàng đợi");
    customerPortalButton = addNav("  ☺  Khu vực khách");
    customerPortalButton->setVisible(false);
    connect(dashboard, &QPushButton::clicked, this, &MainWindow::showDashboard);
    connect(hotels, &QPushButton::clicked, this, &MainWindow::showHotels);
    connect(rooms, &QPushButton::clicked, this, &MainWindow::showRooms);
    connect(customers, &QPushButton::clicked, this, &MainWindow::showCustomers);
    connect(bookings, &QPushButton::clicked, this, &MainWindow::showBookings);
    connect(reviews, &QPushButton::clicked, this, &MainWindow::showReviews);
    connect(services, &QPushButton::clicked, this, &MainWindow::showServices);
    connect(employeePortal, &QPushButton::clicked, this, &MainWindow::showEmployeePortal);
    connect(serveQueue, &QPushButton::clicked, this, &MainWindow::serveNextCustomer);
    connect(customerPortalButton, &QPushButton::clicked,
            this, &MainWindow::showCustomerPortal);
    adminNavButtons = {dashboard, hotels, rooms, customers, bookings, reviews, services};
    employeeNavButtons = {employeePortal, serveQueue};

    layout->addStretch();
    refreshButton = addNav("  ↻  Làm mới dữ liệu");
    connect(refreshButton, &QPushButton::clicked, this, &MainWindow::refreshAll);
    logoutButton = addNav("  ⇥  Đăng xuất");
    connect(logoutButton, &QPushButton::clicked, this, &MainWindow::logoutCustomer);
    return sidebar;
}

QWidget *MainWindow::createLoginPage()
{
    QWidget *page = new QWidget;
    QVBoxLayout *layout = new QVBoxLayout(page);
    layout->setContentsMargins(80, 60, 80, 60);
    layout->setSpacing(18);

    QLabel *title = new QLabel("Đăng nhập hệ thống");
    QFont titleFont = title->font();
    titleFont.setPointSize(24);
    titleFont.setBold(true);
    title->setFont(titleFont);
    QLabel *description = new QLabel(
        "Nhập tài khoản để tự truy cập khu vực phù hợp.");
    loginUsernameEdit = new QLineEdit;
    loginUsernameEdit->setPlaceholderText("Tài khoản");
    loginPasswordEdit = new QLineEdit;
    loginPasswordEdit->setPlaceholderText("Mật khẩu");
    loginPasswordEdit->setEchoMode(QLineEdit::Password);

    QPushButton *loginButton = new QPushButton("Đăng nhập");
    QPushButton *customerRegister = new QPushButton("Đăng ký tài khoản khách hàng");
    QLabel *defaultAdmin = new QLabel("Tài khoản quản trị mặc định: admin / 123");
    defaultAdmin->setStyleSheet("color: #69758B;");

    layout->addStretch();
    layout->addWidget(title);
    layout->addWidget(description);
    layout->addWidget(loginUsernameEdit);
    layout->addWidget(loginPasswordEdit);
    layout->addWidget(loginButton);
    layout->addWidget(customerRegister);
    layout->addWidget(defaultAdmin);
    layout->addStretch();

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
    layout->setContentsMargins(28, 24, 28, 24);
    layout->setSpacing(18);

    QLabel *title = new QLabel("Tổng quan");
    QFont titleFont = title->font();
    titleFont.setPointSize(22);
    titleFont.setBold(true);
    title->setFont(titleFont);

    searchEdit = new QLineEdit;
    searchEdit->setPlaceholderText("Tìm kiếm dữ liệu...");
    searchEdit->setFixedHeight(42);
    searchEdit->setFixedWidth(300);
    connect(searchEdit, &QLineEdit::textChanged, this, &MainWindow::filterTables);

    QHBoxLayout *top = new QHBoxLayout;
    top->addWidget(title);
    top->addStretch();
    top->addWidget(searchEdit);

    QWidget *cardRow = new QWidget;
    QGridLayout *cards = new QGridLayout(cardRow);
    cards->setContentsMargins(0, 0, 0, 0);
    cards->setHorizontalSpacing(16);
    cards->setVerticalSpacing(14);
    int cardIndex = 0;

    auto makeCard = [cards, &cardIndex](const QString &titleText, QLabel **valueOut,
                                        const QString &color) {
        QWidget *card = new QWidget;
        card->setFixedHeight(130);
        card->setStyleSheet(QString("background: white; border-radius: 12px; "
                                    "border-left: 5px solid %1;").arg(color));
        QVBoxLayout *cardLayout = new QVBoxLayout(card);
        cardLayout->setContentsMargins(22, 18, 20, 18);
        QLabel *label = new QLabel(titleText);
        label->setStyleSheet("color: #7A8499;");
        QLabel *value = new QLabel("0");
        QFont font = value->font();
        font.setPointSize(26);
        font.setBold(true);
        value->setFont(font);
        cardLayout->addWidget(label);
        cardLayout->addWidget(value);
        cards->addWidget(card, cardIndex / 3, cardIndex % 3);
        ++cardIndex;
        *valueOut = value;
    };

    makeCard("KHÁCH SẠN", &hotelCardValue, "#5668D9");
    makeCard("PHÒNG", &roomCardValue, "#28A745");
    makeCard("KHÁCH HÀNG", &customerCardValue, "#F5A623");
    makeCard("ĐẶT PHÒNG", &bookingCardValue, "#E85D75");
    makeCard("ĐANG LƯU TRÚ", &checkedInCardValue, "#168AAD");
    makeCard("ĐÃ CHECK-OUT", &checkedOutCardValue, "#218838");
    makeCard("SỐ DỊCH VỤ", &serviceCardValue, "#F5A623");
    makeCard("DỊCH VỤ ĐÃ XÁC NHẬN", &serviceConfirmedCardValue, "#7A5AF8");
    makeCard("TỔNG DOANH THU", &totalRevenueCardValue, "#5668D9");
    makeCard("CÔNG NỢ ĐÃ CHECK-OUT", &checkoutReceivableCardValue, "#218838");
    makeCard("TIỀN DỊCH VỤ ĐÃ THANH TOÁN", &paidServiceCardValue, "#F5A623");

    revenueChart = new RevenueChartWidget;
    revenueChart->setStyleSheet("background: white; border-radius: 12px;");

    layout->addLayout(top);
    layout->addWidget(cardRow);
    layout->addWidget(revenueChart, 1);
    return page;
}

QWidget *MainWindow::createTablePage(const QString &title,
                                     const QStringList &headers,
                                     QTableWidget **table,
                                     bool hasAddButton)
{
    QWidget *page = new QWidget;
    QVBoxLayout *layout = new QVBoxLayout(page);
    layout->setContentsMargins(28, 24, 28, 24);
    layout->setSpacing(16);

    QLabel *titleLabel = new QLabel(title);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(22);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);
    QHBoxLayout *top = new QHBoxLayout;
    top->addWidget(titleLabel);
    top->addStretch();
    if (hasAddButton) {
        QPushButton *add = new QPushButton("+ Thêm mới");
        add->setStyleSheet("background: #5668D9; color: white; border: none;"
                           "border-radius: 8px; padding: 9px 16px; font-weight: 600;");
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
    auto addAction = [this, &top](const QString &text, void (MainWindow::*handler)()) {
        QPushButton *button = new QPushButton(text);
        connect(button, &QPushButton::clicked, this, handler);
        top->addWidget(button);
    };
    if (title == "Khách sạn") {
        addAction("Sửa", &MainWindow::editHotel);
        addAction("Xóa", &MainWindow::deleteHotel);
    } else if (title == "Phòng") {
        addAction("Sửa", &MainWindow::editRoom);
        addAction("Xóa", &MainWindow::deleteRoom);
    } else if (title == "Khách hàng") {
        addAction("Sửa", &MainWindow::editCustomer);
        addAction("Xóa", &MainWindow::deleteCustomer);
    } else if (title == "Đặt phòng") {
        addAction("Sửa", &MainWindow::editBooking);
        addAction("Hủy", &MainWindow::cancelBooking);
        addAction("Xóa", &MainWindow::deleteBooking);
    } else if (title == "Dịch vụ") {
        addAction("Sửa", &MainWindow::editService);
        addAction("Xóa", &MainWindow::deleteService);
        addAction("Duyệt yêu cầu", &MainWindow::approveServiceRequest);
        addAction("Từ chối yêu cầu", &MainWindow::rejectServiceRequest);
    }
    layout->addLayout(top);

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
    layout->addWidget(*table);
    return page;
}

static QString dataFilePath(const QString &name)
{
    const QString appPath = QApplication::applicationDirPath() + "/" + name;
    if (QFile::exists(appPath))
        return appPath;
    const QString currentPath = QDir::currentPath() + "/" + name;
    if (QFile::exists(currentPath))
        return currentPath;
    const QString parentPath = QFileInfo(QApplication::applicationDirPath())
                                   .dir().filePath(name);
    if (QFile::exists(parentPath))
        return parentPath;
    return appPath;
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

void MainWindow::updateSupportUnreadBadge()
{
    if (!employeeInboxButton)
        return;
    int unread = 0;
    if (!currentEmployee.isEmpty()) {
        QFile file(dataFilePath("support_chats.txt"));
        if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            QTextStream stream(&file);
            while (!stream.atEnd()) {
                const QStringList fields = stream.readLine().split('\t');
                if (fields.size() < 5 || fields[1] != currentEmployee ||
                    fields[2] == currentEmployee)
                    continue;
                if (fields.size() < 6 || fields[5] != "1")
                    ++unread;
            }
        }
    }
    employeeInboxButton->setText(unread > 0
        ? QString("Hộp thư CSKH  •  %1 mới").arg(unread)
        : "Hộp thư CSKH");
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
    if (customerSessionLabel)
        customerSessionLabel->setText(currentCustomer.isEmpty()
                                           ? "Chưa đăng nhập"
                                           : "Đã đăng nhập: " + currentCustomer);
    if (employeeSessionLabel)
        employeeSessionLabel->setText(currentEmployee.isEmpty()
                                          ? "Chưa đăng nhập nhân viên"
                                          : "Đã đăng nhập: " + currentEmployee);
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
        const QColor statusColor = approvalStatus == "4" ? QColor("#218838")
                                 : approvalStatus == "1" ? QColor("#1769AA")
                                 : approvalStatus == "0" || approvalStatus.isEmpty()
                                     ? QColor("#A15C00")
                                     : QColor("#B42318");
        employeeServiceTable->item(r, 9)->setForeground(statusColor);
    }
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
    const QString type = QInputDialog::getItem(this, "Thêm dịch vụ", "Loại:",
                                               types, 0, false, &ok);
    if (!ok)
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
        const QString state = QInputDialog::getItem(this, "Sửa dịch vụ", "Trạng thái:",
                                                     states, record[4] == "1" ? 1 : 0,
                                                     false, &ok);
        if (!ok)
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
    const QStringList groups = {
        "Dịch vụ trong khách sạn",
        "Dịch vụ ngoài / phương tiện"
    };
    bool ok = false;
    const QString group = QInputDialog::getItem(
        this, "Đặt dịch vụ", "Chọn nhóm dịch vụ:", groups, 0, false, &ok);
    if (!ok)
        return;

    const QStringList hotelTypes = {
        "ROOM_SERVICE", "HOUSEKEEPING", "AMENITY", "LAUNDRY", "SPA",
        "RESTAURANT", "LUGGAGE", "LATE_CHECKOUT", "CONCIERGE"
    };
    const QStringList vehicleTypes = {
        "MOTORBIKE", "CAR_RENTAL", "CHAUFFEUR", "SHUTTLE", "RIDE"
    };
    QStringList choices;
    for (const QStringList &service : readPipeFile("services.txt")) {
        if (service.size() < 5 || service[4] != "1")
            continue;
        const bool insideHotel = hotelTypes.contains(service[2]);
        if ((group == "Dịch vụ trong khách sạn" && insideHotel) ||
            (group != "Dịch vụ trong khách sạn" &&
             (vehicleTypes.contains(service[2]) || !insideHotel))) {
            choices.append(QString("%1 | %2 | %3 VND")
                               .arg(service[0], service[1],
                                    formatMoney(service[3])));
        }
    }
    if (choices.isEmpty()) {
        QMessageBox::information(this, "Dịch vụ", "Hiện chưa có dịch vụ hoạt động.");
        return;
    }
    const QString choice = QInputDialog::getItem(this, "Đặt dịch vụ", "Chọn dịch vụ:",
                                                  choices, 0, false, &ok);
    if (!ok)
        return;
    const QString serviceId = choice.section(" | ", 0, 0);
    QString serviceName, serviceType, unit;
    double unitPrice = 0;
    for (const QStringList &service : readPipeFile("services.txt")) {
        if (service.size() >= 5 && service[0] == serviceId) {
            serviceName = service[1];
            serviceType = service[2];
            unitPrice = service[3].toDouble();
            if (serviceType == "MOTORBIKE" || serviceType == "CAR_RENTAL")
                unit = "ngay";
            else if (serviceType == "RIDE" || serviceType == "CHAUFFEUR" ||
                     serviceType == "SHUTTLE")
                unit = "km";
            else
                unit = "yeu cau";
            break;
        }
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
    QDialog bookingDialog(this);
    bookingDialog.setWindowTitle("Chọn mã check-in");
    bookingDialog.resize(760, 560);
    QVBoxLayout *bookingLayout = new QVBoxLayout(&bookingDialog);
    QLabel *bookingTitle = new QLabel("Chọn phòng đã check-in");
    QFont bookingTitleFont = bookingTitle->font();
    bookingTitleFont.setPointSize(18);
    bookingTitleFont.setBold(true);
    bookingTitle->setFont(bookingTitleFont);
    bookingLayout->addWidget(bookingTitle);
    QScrollArea *bookingScroll = new QScrollArea;
    bookingScroll->setWidgetResizable(true);
    QWidget *bookingList = new QWidget;
    QVBoxLayout *bookingListLayout = new QVBoxLayout(bookingList);
    bookingListLayout->setContentsMargins(10, 10, 10, 10);
    bookingListLayout->setSpacing(10);
    QString bookingId;
    for (const QStringList &booking : checkedInBookings) {
        QString hotelName = booking[2];
        for (const QStringList &hotel : readPipeFile("hotels.txt"))
            if (hotel.size() >= 2 && hotel[0] == booking[2]) {
                hotelName = hotel[1];
                break;
            }
        const QString arrival = booking[10] +
            (booking[14].isEmpty() ? QString() : " " + booking[14]);
        QPushButton *card = new QPushButton(
            QString("Mã check-in #%1\nKhách sạn: %2\nPhòng: %3 | Loại: %4\nNgày nhận: %5")
                .arg(booking[0], hotelName,
                     booking[3] == "0" ? "Chưa có phòng" : booking[3],
                     booking[11], arrival));
        card->setMinimumHeight(112);
        card->setStyleSheet(
            "text-align: left; padding: 12px; background: white;"
            "border: 1px solid #DCE4F0; border-radius: 10px;");
        QObject::connect(card, &QPushButton::clicked, &bookingDialog,
                         [&bookingDialog, &bookingId, booking] {
            bookingId = booking[0];
            bookingDialog.accept();
        });
        bookingListLayout->addWidget(card);
    }
    bookingListLayout->addStretch();
    bookingScroll->setWidget(bookingList);
    bookingLayout->addWidget(bookingScroll);
    QPushButton *bookingClose = new QPushButton("Đóng");
    bookingLayout->addWidget(bookingClose, 0, Qt::AlignRight);
    QObject::connect(bookingClose, &QPushButton::clicked,
                     &bookingDialog, &QDialog::reject);
    if (bookingDialog.exec() != QDialog::Accepted || bookingId.isEmpty())
        return;
    double quantity = 1;
    double customTotal = -1;
    QString note;
    if (serviceType == "AMENITY") {
        const QStringList itemNames = {"Khăn ướt", "Bia", "Nước lọc",
                                       "Nước ngọt", "Snack"};
        const QList<double> prices = {10000, 35000, 10000, 15000, 20000};
        QList<QCheckBox *> checks;
        QList<QSpinBox *> quantities;
        QDialog dialog(this);
        dialog.setWindowTitle("Chọn đồ dùng thêm");
        dialog.resize(480, 380);
        QVBoxLayout *layout = new QVBoxLayout(&dialog);
        QLabel *intro = new QLabel("Chọn nhiều món cùng lúc và nhập số lượng từng món.");
        intro->setWordWrap(true);
        QFormLayout *form = new QFormLayout;
        for (int i = 0; i < itemNames.size(); ++i) {
            QCheckBox *check = new QCheckBox(
                QString("%1 - %2 VND")
                    .arg(itemNames[i],
                         formatMoney(QString::number(prices[i], 'f', 0))));
            QSpinBox *count = new QSpinBox;
            count->setRange(0, 20);
            count->setValue(0);
            count->setEnabled(false);
            connect(check, &QCheckBox::toggled, count, [count](bool checked) {
                count->setEnabled(checked);
                count->setValue(checked ? 1 : 0);
            });
            form->addRow(check, count);
            checks.append(check);
            quantities.append(count);
        }
        QPushButton *confirm = new QPushButton("Thêm vào yêu cầu");
        QPushButton *cancel = new QPushButton("Hủy");
        QHBoxLayout *buttons = new QHBoxLayout;
        buttons->addStretch();
        buttons->addWidget(cancel);
        buttons->addWidget(confirm);
        connect(confirm, &QPushButton::clicked, &dialog, &QDialog::accept);
        connect(cancel, &QPushButton::clicked, &dialog, &QDialog::reject);
        layout->addWidget(intro);
        layout->addLayout(form);
        layout->addStretch();
        layout->addLayout(buttons);
        if (dialog.exec() != QDialog::Accepted)
            return;
        customTotal = 0;
        quantity = 0;
        QStringList details;
        for (int i = 0; i < itemNames.size(); ++i) {
            if (!checks[i]->isChecked())
                continue;
            const int count = quantities[i]->value();
            if (count <= 0)
                continue;
            quantity += count;
            customTotal += prices[i] * count;
            details.append(QString("%1 x %2 (%3 VND)")
                               .arg(itemNames[i]).arg(count)
                               .arg(formatMoney(QString::number(prices[i], 'f', 0))));
        }
        if (details.isEmpty()) {
            QMessageBox::information(this, "Đồ dùng thêm", "Hãy chọn ít nhất một món.");
            return;
        }
        unit = "món";
        note = details.join(", ");
    } else {
        quantity = QInputDialog::getDouble(this, "Đặt dịch vụ",
                                            "Số lượng (" + unit + "):",
                                            1, 0.1, 365, 1, &ok);
        if (!ok)
            return;
        note = QInputDialog::getText(this, "Đặt dịch vụ", "Ghi chú:",
                                     QLineEdit::Normal, "", &ok).trimmed();
        if (!ok)
            return;
    }
    if (note.contains('|')) {
        QMessageBox::warning(this, "Dữ liệu không hợp lệ", "Ghi chú không được chứa ký tự |.");
        return;
    }
    QList<QStringList> requests = readPipeFile("rentals.txt");
    int nextId = 1;
    for (const QStringList &request : requests)
        if (!request.isEmpty())
            nextId = qMax(nextId, request[0].toInt() + 1);
    const double total = customTotal >= 0 ? customTotal : unitPrice * quantity;
    requests.append({QString::number(nextId), bookingId, serviceId, currentCustomer,
                     "0", "0.0", QString::number(unitPrice, 'f', 0),
                     QString::number(total, 'f', 0), "0",
                     QString::number(quantity, 'f', 1), unit, note,
                     QString::number(QDateTime::currentSecsSinceEpoch())});
    saveLines("rentals.txt", requests);
    refreshAll();
    QMessageBox::information(this, "Đặt dịch vụ",
                             QString("Đã gửi yêu cầu #%1: %2.")
                                 .arg(nextId).arg(serviceName));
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

    bool ok = false;
    const QString bookingChoice = QInputDialog::getItem(
        this, "Chọn booking", "Chọn booking đang lưu trú:", bookingChoices,
        0, false, &ok);
    if (!ok)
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

    const QStringList actions = {"Gọi điện", "Nhắn tin"};
    const QString action = QInputDialog::getItem(
        this, "Chăm sóc khách hàng", "Bạn muốn làm gì?", actions, 0, false, &ok);
    if (!ok)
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

    const QString employeeChoice = QInputDialog::getItem(
        this, "Chọn nhân viên", "Chọn nhân viên để nhắn tin:", employees,
        0, false, &ok);
    if (!ok)
        return;
    const QString employeeUsername = employeeChoice.section('|', 2, 2).trimmed();

    QDialog dialog(this);
    dialog.setWindowTitle("Trò chuyện với chăm sóc khách hàng");
    dialog.resize(650, 500);
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    QLabel *heading = new QLabel("Trao đổi với " + employeeChoice.section('|', 0, 0).trimmed());
    heading->setStyleSheet("font-size: 18px; font-weight: 700; color: #172033;");
    QScrollArea *historyScroll = new QScrollArea;
    historyScroll->setWidgetResizable(true);
    historyScroll->setStyleSheet(
        "background: white; border: 1px solid #DCE4F0; border-radius: 12px;");
    QWidget *history = new QWidget;
    history->setStyleSheet("background: white;");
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
    QHBoxLayout *quickReplies = new QHBoxLayout;
    for (const QString reply : {"Tôi cần hỗ trợ", "Đã rõ, cảm ơn", "Tôi cần nhân viên đến phòng"}) {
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

        QFile file(dataFilePath("support_chats.txt"));
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
            return;
        QTextStream stream(&file);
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
    bool ok = false;
    const QString choice = QInputDialog::getItem(
        this, "Hủy dịch vụ", "Chọn yêu cầu cần hủy:", choices, 0, false, &ok);
    if (!ok)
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
            bool exists = false;
            for (const QString &entry : conversations)
                if (entry.section('|', 0, 0).trimmed() == customer)
                    exists = true;
            if (!exists) {
                const int unread = unreadByCustomer.value(customer);
                conversations.append(unread > 0
                    ? customer + " | " + QString::number(unread) +
                          " tin chưa đọc | " + fields[4]
                    : customer + " | " + fields[4]);
            }
        }
    }
    if (conversations.isEmpty()) {
        QMessageBox::information(this, "Hộp thư CSKH", "Chưa có tin nhắn khách hàng.");
        return;
    }
    bool ok = false;
    const QString choice = QInputDialog::getItem(
        this, "Hộp thư CSKH", "Chọn cuộc trò chuyện:", conversations, 0, false, &ok);
    if (!ok)
        return;
    const QString customerUsername = choice.section('|', 0, 0).trimmed();

    QDialog dialog(this);
    dialog.setWindowTitle("Chăm sóc khách hàng · " + customerUsername);
    dialog.resize(650, 500);
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    QLabel *heading = new QLabel("Cuộc trò chuyện với " + customerUsername);
    heading->setStyleSheet("font-size: 18px; font-weight: 700; color: #172033;");
    QScrollArea *historyScroll = new QScrollArea;
    historyScroll->setWidgetResizable(true);
    historyScroll->setStyleSheet(
        "background: white; border: 1px solid #DCE4F0; border-radius: 12px;");
    QWidget *history = new QWidget;
    history->setStyleSheet("background: white;");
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
    QHBoxLayout *quickReplies = new QHBoxLayout;
    for (const QString reply : {"Đã ghi nhận yêu cầu", "Nhân viên sẽ hỗ trợ ngay", "Xin quý khách vui lòng đợi"}) {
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
    const QString roleFile = customerAccount ? "customers.txt" : "employees.txt";
    const QString username = customerAccount ? currentCustomer : currentEmployee;
    if (username.isEmpty() || currentAdmin) {
        QMessageBox::information(this, "Tài khoản", "Không tìm thấy tài khoản đang đăng nhập.");
        return;
    }
    QList<QStringList> accounts = readPipeFile(roleFile);
    for (QStringList &account : accounts) {
        if (account.size() < 4 || account[0] != username)
            continue;
        bool ok = false;
        const QString name = QInputDialog::getText(
            this, "Cập nhật tài khoản", "Họ và tên:", QLineEdit::Normal,
            account[2], &ok).trimmed();
        if (!ok)
            return;
        const QString phone = QInputDialog::getText(
            this, "Cập nhật tài khoản", "Số điện thoại:", QLineEdit::Normal,
            account[3], &ok).trimmed();
        if (!ok)
            return;
        if (name.isEmpty() || name.contains('|') || phone.contains('|')) {
            QMessageBox::warning(this, "Tài khoản", "Thông tin không hợp lệ.");
            return;
        }
        account[2] = name;
        account[3] = phone;
        saveLines(roleFile, accounts);
        refreshAll();
        QMessageBox::information(this, "Tài khoản", "Đã cập nhật hồ sơ.");
        return;
    }
    QMessageBox::warning(this, "Tài khoản", "Không tìm thấy hồ sơ trong dữ liệu.");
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
    rooms[index][2] = type.trimmed();
    rooms[index][3] = QString::number(price, 'f', 2);
    if (QMessageBox::question(this, "Ảnh phòng",
                              "Bạn có muốn thay đổi ảnh phòng?",
                              QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {
        const QString imagePath = chooseAndStoreImage(
            this, "Chọn ảnh phòng",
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
    if (referencesCustomer("bookings.txt", 1) || referencesCustomer("reviews.txt", 0)) {
    QMessageBox::warning(this, "Không thể xóa",
                         "Khách hàng còn booking hoặc đánh giá liên quan.");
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
    if (waitingQueue.isEmpty()) {
        QMessageBox::information(this, "Hàng đợi", "Hiện không có khách đang chờ.");
        return;
    }
    const QString next = waitingQueue.takeFirst();
    QMessageBox::information(this, "Hàng đợi", "Đang phục vụ: " + next);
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
    const QString hotelChoice = QInputDialog::getItem(
        this, "Tạo tài khoản nhân viên", "Khách sạn phụ trách:",
        hotelChoices, 0, false, &ok);
    if (!ok)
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

    if (username == "admin" && password == "123") {
        currentEmployee = username;
        currentAdmin = true;
        currentCustomer.clear();
        refreshAll();
        QMessageBox::information(this, "Đăng nhập", "Đăng nhập quản trị thành công.");
        return;
    }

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

    for (const QStringList &customer : readPipeFile("customers.txt")) {
        if (customer.size() >= 4 && customer[0] == username &&
            customer[1] == password) {
            currentCustomer = username;
            currentEmployee.clear();
            currentAdmin = false;
            refreshAll();
            QMessageBox::information(this, "Đăng nhập", "Đăng nhập khách hàng thành công.");
            return;
        }
    }

    QMessageBox::warning(this, "Đăng nhập", "Sai tài khoản hoặc mật khẩu.");
}

void MainWindow::loginAdmin()
{
    const QString username = loginUsernameEdit->text().trimmed();
    const QString password = loginPasswordEdit->text();
    if (username == "admin" && password == "123") {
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
    bool ok = false;
    QString hotelId;
    if (!chooseHotelForBooking(this, hotelId))
        return;

    QList<QStringList> availableRooms;
    for (const QStringList &room : readPipeFile("rooms.txt"))
        if (room.size() >= 5 && room[1] == hotelId && room[4] == "1")
            availableRooms.append(room);
    if (availableRooms.isEmpty()) {
        QMessageBox::information(this, "Đặt phòng",
                                 "Khách sạn hiện không còn phòng trống.");
        return;
    }
    const int quantity = QInputDialog::getInt(this, "Đặt phòng", "Số phòng muốn đặt:",
                                              1, 1, availableRooms.size(), 1, &ok);
    if (!ok) return;

    QList<QStringList> selectedRooms;
    if (!chooseAvailableRoomsForBooking(this, hotelId, quantity, selectedRooms))
        return;

    const int nights = QInputDialog::getInt(this, "Đặt phòng", "Số đêm:",
                                            1, 1, 365, 1, &ok);
    if (!ok) return;
    const QString arrivalText = QInputDialog::getText(
        this, "Đặt phòng", "Ngày nhận phòng (dd/MM/yyyy):", QLineEdit::Normal,
        QDate::currentDate().toString("dd/MM/yyyy"), &ok);
    if (!ok) return;
    const QDate arrivalDate = QDate::fromString(arrivalText.trimmed(), "dd/MM/yyyy");
    if (!arrivalDate.isValid() || arrivalDate <= QDate::currentDate() ||
        arrivalDate.toString("dd/MM/yyyy") != arrivalText.trimmed()) {
        QMessageBox::warning(this, "Đặt phòng",
                             "Ngày nhận phải hợp lệ và nằm trong tương lai (dd/MM/yyyy).");
        return;
    }
    const QString arrivalTime = QInputDialog::getText(
        this, "Đặt phòng", "Giờ nhận phòng dự kiến (HH:mm):",
        QLineEdit::Normal, "14:00", &ok).trimmed();
    if (!ok) return;
    const QTime parsedArrivalTime = QTime::fromString(arrivalTime, "HH:mm");
    if (!parsedArrivalTime.isValid() ||
        parsedArrivalTime.toString("HH:mm") != arrivalTime) {
        QMessageBox::warning(this, "Đặt phòng",
                             "Giờ nhận phòng phải theo định dạng 24 giờ HH:mm.");
        return;
    }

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
            "text-align: left; padding: 12px; background: white;"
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
    bool ok = false;
    const QString selected = QInputDialog::getItem(this, "Đánh giá", "Booking:",
                                                    eligible, 0, false, &ok);
    if (!ok) return;
    const QString id = selected.section(" | ", 0, 0).mid(1);
    const int rating = QInputDialog::getInt(this, "Đánh giá", "Số sao:",
                                            5, 1, 5, 1, &ok);
    if (!ok) return;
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
    waitingQueue.append(currentCustomer + " tại " + hotelId);
    int hotelPosition = 0;
    for (const QString &entry : waitingQueue)
        if (entry.endsWith("tại " + hotelId))
            ++hotelPosition;
    QMessageBox::information(this, "Hàng đợi",
                             QString("Đã vào hàng đợi tại %1.\nVị trí của bạn: %2")
                                 .arg(hotelName).arg(hotelPosition));
}
