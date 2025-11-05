#include <QApplication>
#include <QTabWidget>
#include <QWebEngineView>
#include <QVBoxLayout>
#include <QWidget>
#include <QPushButton>
#include <QUrl>
#include <QMenu>
#include <QDebug>
#include <QWebEngineProfile>
#include <QWebEngineNewWindowRequest>


void addWebViewTab(QTabWidget *tabWidget, const QUrl &url, const QString &title = "New Tab") {
    if (tabWidget->count() == 4) return;
    auto *webView = new QWebEngineView();
    int index = tabWidget->addTab(webView, title);
    webView->load(url);
    tabWidget->setCurrentIndex(index);
    tabWidget->setTabsClosable(true);
    tabWidget->setMovable(true);

    QObject::connect(webView->page(), &QWebEnginePage::newWindowRequested,
                     [tabWidget](QWebEngineNewWindowRequest &request) {
                         qDebug() << "new window requested" << request.requestedUrl().toString();
                         addWebViewTab(tabWidget, request.requestedUrl(), "Google");
                     });

    // Enable DevTools via right-click
    QObject::connect(webView, &QWebEngineView::customContextMenuRequested, [webView](const QPoint &pos) {
        QMenu menu;
        QAction *inspectAction = menu.addAction("Inspect Element");
        QAction *selected = menu.exec(webView->mapToGlobal(pos));
        if (selected == inspectAction) {
            auto *inspector = new QWebEngineView();
            inspector->setWindowTitle("DevTools");
            webView->page()->setDevToolsPage(inspector->page());
            inspector->resize(800, 600);
            inspector->show();
        }
    });

    webView->setContextMenuPolicy(Qt::CustomContextMenu);
    // Update tab title dynamically
    QObject::connect(webView, &QWebEngineView::titleChanged, [tabWidget, webView](const QString &newTitle) {
        if (const int index = tabWidget->indexOf(webView); index != -1) {
            tabWidget->setTabText(index, newTitle);
        }
    });
}

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);


    QWidget window;
    // window->setStyleShee/t("background-color: #2d2d30; color: white;");

    auto layout = new QVBoxLayout(&window);


    /// Tab widget
    auto *tabWidget = new QTabWidget();
    layout->addWidget(tabWidget);

    auto *addTabButton = new QPushButton("+");
    addTabButton->setFixedSize(25, 25);
    addTabButton->setToolTip("Open new tab");
    tabWidget->setCornerWidget(addTabButton, Qt::TopRightCorner);

    addWebViewTab(tabWidget, QUrl("https://www.medkart.in"), "Medkart");

    QObject::connect(tabWidget, &QTabWidget::tabCloseRequested, [tabWidget](int index) {
        if (tabWidget->count() == 1) return;
        QWidget *widget = tabWidget->widget(index);
        tabWidget->removeTab(index);
        qDebug() << "tab is closed";
        delete widget;
    });

    QObject::connect(addTabButton, &QPushButton::clicked, [&]() {
        addWebViewTab(tabWidget, QUrl("https://www.google.com"), "Google");
    });

    window.resize(1024, 900);
    window.show();

    return app.exec();
}
