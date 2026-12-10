#ifndef EDITMULTIPLEPROFILEACCOUNTSDIALOG_H
#define EDITMULTIPLEPROFILEACCOUNTSDIALOG_H

#include <QDialog>

namespace Ui {
class EditMultipleProfileAccountsDialog;
}

class EditMultipleProfileAccountsDialog : public QDialog
{
    Q_OBJECT

public:
    explicit EditMultipleProfileAccountsDialog(QWidget *parent = nullptr);

    explicit EditMultipleProfileAccountsDialog(bool login, int serverLoc, QString serverName, int channelIndex, int characterIndex, QWidget* parent = nullptr);

    ~EditMultipleProfileAccountsDialog();

    bool getAutoLogin() const;
    int getServerLocation() const;
    QString getServerName() const;
    int getChannel() const;
    int getCharacter() const;

private slots:
    void on_loginCheckBox_stateChanged(int arg1);

    void on_addProfAccountButton_clicked();

private:
    Ui::EditMultipleProfileAccountsDialog *ui;

    bool autoLogin;
    int serverLocation;
    QString serverName;
    int channel;
    int character;
};

#endif // EDITMULTIPLEPROFILEACCOUNTSDIALOG_H
