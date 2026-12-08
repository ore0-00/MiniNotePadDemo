#include<QMainWindow>

class QPlainTextEdit;
class QMenuBar;
class QStatusBar;

class MainWindow : public QMainWindow
{
    Q_OBJECT
    
    public:
    MainWindow();
    void setupMenuBar();
    void setupStatusBar();

    void openFile();
    void saveFile();

    signals:
    void fileOpened();
    void fileSaved();

    private:
    QPlainTextEdit* MainEditArea = nullptr;
    QMenuBar* MenuBar = nullptr;
    QStatusBar* statusBar = nullptr;
    QString currentFilePath;
};