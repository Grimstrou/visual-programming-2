#ifndef USERSELECTIONDIALOG_H
#define USERSELECTIONDIALOG_H

#include <QDialog>

class QListWidget;
class QPushButton;

class UserSelectionDialog : public QDialog
{
    Q_OBJECT
public:
    explicit UserSelectionDialog(QWidget *parent = nullptr);

    QString selectedFile() const;

private slots:
    void chooseFile();

private:
    QListWidget *m_list;
    QPushButton *m_browseButton;
};

#endif 
