#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QEvent>
#include <QLabel>
#include <QList>
#include <QLineEdit>
#include <QMainWindow>
#include <QHash>
#include <QPushButton>
#include <QResizeEvent>
#include <QStackedWidget>
#include <QTabWidget>
#include <QTableWidget>
#include <QTimer>
#include <QString>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void loginUnified();
    void loginAdmin();
    void loginEmployee();
    void loginCustomer();
    void showDashboard();
    void showHotels();
    void showRooms();
    void showCustomers();
    void showBookings();
    void showReviews();
    void showServices();
    void showCustomerPortal();
    void showEmployeePortal();
    void addHotel();
    void addRoom();
    void addCustomer();
    void addBooking();
    void addService();
    void manageAmenityMenu();
    void editService();
    void deleteService();
    void approveServiceRequest();
    void rejectServiceRequest();
    void completeServiceRequest();
    void customerRequestService();
    void customerCare();
    void customerCancelService();
    void employeeChatInbox();
    void updateOwnAccount();
    void editHotel();
    void deleteHotel();
    void editRoom();
    void deleteRoom();
    void editCustomer();
    void deleteCustomer();
    void editBooking();
    void cancelBooking();
    void deleteBooking();
    void checkInBooking();
    void checkOutBooking();
    void exportInvoice();
    void registerEmployee();
    void manageEmployees();
    void logoutEmployee();
    void serveNextCustomer();
    void logoutCustomer();
    void registerCustomer();
    void customerBookRoom();
    void customerCancelBooking();
    void customerShowHistory();
    void customerAddReview();
    void customerJoinQueue();
    void customerRestaurantGuide();
    void refreshAll();
    void filterTables(const QString &text);
    void toggleTheme();

private:
    void resizeEvent(QResizeEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;
    void applyLuxuryLightTheme();
    void restoreDarkTheme();
    void applyLightThemeToTree(QWidget *root, bool saveOriginals);
    QWidget *createLoginPage();
    QWidget *createSidebar();
    QWidget *createDashboard();
    QWidget *createTablePage(const QString &title,
                             const QStringList &headers,
                             QTableWidget **table,
                             bool hasAddButton);
    void loadHotels();
    void loadRooms();
    void loadCustomers();
    void loadBookings();
    void loadReviews();
    void loadServices();
    void loadServiceRequests();
    void updateRevenueChart();
    bool exportInvoiceForBooking(const QString &id);
    void saveLines(const QString &fileName,
                   const QList<QStringList> &rows);
    int selectedRow(QTableWidget *table);
    void updateAccessControl();
    void updateSupportUnreadBadge();
    int countUnreadForEmployee(const QString &employeeUsername) const;
    int countUnreadForCustomer(const QString &customerUsername) const;
    QWidget *createCustomerPortalPage();
    QWidget *createEmployeePortalPage();
    void refreshPortalSummaries();

    QStackedWidget *stack;
    QWidget *sidebar;
    QLabel *sidebarUserName;
    QLabel *sidebarUserRole;
    QLineEdit *loginUsernameEdit;
    QLineEdit *loginPasswordEdit;
    QPushButton *customerPortalButton;
    QPushButton *logoutButton;
    QPushButton *refreshButton;
    QPushButton *employeeRegisterButton;
    QPushButton *employeeInboxButton;
    QPushButton *employeeNavButton;
    QPushButton *customerCareButton;
    QWidget *employeeUnreadBanner;
    QLabel *employeeUnreadBannerLabel;
    QWidget *customerUnreadBanner;
    QLabel *customerUnreadBannerLabel;
    QTabWidget *employeeTabs;
    QLabel *empPendingCheckInValue;
    QLabel *empCheckedInValue;
    QLabel *empPendingServiceValue;
    QLabel *empUnreadMsgValue;
    QLabel *custStayCountValue;
    QLabel *custServiceCountValue;
    QLabel *custUnreadMsgValue;
    QList<QPushButton *> adminNavButtons;
    QList<QPushButton *> employeeNavButtons;
    QLineEdit *searchEdit;
    QTableWidget *hotelTable;
    QTableWidget *roomTable;
    QTableWidget *customerTable;
    QTableWidget *bookingTable;
    QTableWidget *reviewTable;
    QTableWidget *serviceTable;
    QLabel *customerSessionLabel;
    QLabel *employeeSessionLabel;
    QTableWidget *employeeBookingTable;
    QTableWidget *employeeServiceTable;
    QWidget *revenueChart;
    QTimer *unreadPollTimer;
    QWidget *snowfallWidget;
    bool currentAdmin = false;
    QString currentCustomer;
    QString currentEmployee;
    QStringList waitingQueue;
    QLabel *hotelCardValue;
    QLabel *roomCardValue;
    QLabel *customerCardValue;
    QLabel *bookingCardValue;
    QLabel *checkedInCardValue;
    QLabel *checkedOutCardValue;
    QLabel *serviceCardValue;
    QLabel *serviceConfirmedCardValue;
    QLabel *totalRevenueCardValue;
    QLabel *checkoutReceivableCardValue;
    QLabel *paidServiceCardValue;
    QPushButton *themeToggleButton;
    bool lightTheme = false;
    bool inLightStyleTransform = false;
    QHash<QWidget *, QString> widgetStylesheets;
};

#endif
