#include<QDialog>
#include<QHBoxLayout>
#include<QString>

class FileDirDialog : public QDialog
{
    Q_OBJECT

    public:
    FileDirDialog();
    QString path() {return absolutePath;}

    private:
    void accept(QString currentPath);

    private:
    QHBoxLayout* subWidgets = nullptr;
    QString absolutePath;
};