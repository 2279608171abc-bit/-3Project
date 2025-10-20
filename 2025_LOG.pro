QT       += core gui sql serialport widgets charts

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    admin_devicedao.cpp \
    admin_devicepage.cpp \
    admin_userdao.cpp \
    admin_userpage.cpp \
    adminoperationinterface.cpp \
    alarm_recordsdao.cpp \
    alarm_rulesdao.cpp \
    alarmengine.cpp \
    alertmanager.cpp \
    datadao.cpp \
    datamonitorpage.cpp \
    deldevicegroup.cpp \
    device_addnewgroup.cpp \
    device_grouppage.cpp \
    devicegrouprename.cpp \
    historydatapage.cpp \
    loadqss.cpp \
    login_bar.cpp \
    loghelper.cpp \
    logmanager.cpp \
    main.cpp \
    passwordhelper.cpp \
    realtimemonitorpage.cpp \
    registrationinterface.cpp \
    serialsimulatordata.cpp \
    systemlogsdao.cpp \
    userdao.cpp \
    userdatamenu.cpp \
    useroperationinterface.cpp \
    userregistermenu.cpp \
    userreviseinfo.cpp \
    userrevisepwd.cpp \
    viewpersonalinformation.cpp \
    widget.cpp

HEADERS += \
    admin_devicedao.h \
    admin_devicepage.h \
    admin_userdao.h \
    admin_userpage.h \
    adminoperationinterface.h \
    alarm_recordsdao.h \
    alarm_rulesdao.h \
    alarmengine.h \
    alertmanager.h \
    datadao.h \
    datamonitorpage.h \
    deldevicegroup.h \
    device_addnewgroup.h \
    device_grouppage.h \
    devicegrouprename.h \
    historydatapage.h \
    loadqss.h \
    login_bar.h \
    loghelper.h \
    logmanager.h \
    passwordhelper.h \
    realtimemonitorpage.h \
    registrationinterface.h \
    serialsimulatordata.h \
    systemlogsdao.h \
    userdao.h \
    userdatamenu.h \
    useroperationinterface.h \
    userregistermenu.h \
    userreviseinfo.h \
    userrevisepwd.h \
    viewpersonalinformation.h \
    widget.h

FORMS += \
    admin_devicepage.ui \
    admin_userpage.ui \
    adminoperationinterface.ui \
    alertmanager.ui \
    datamonitorpage.ui \
    deldevicegroup.ui \
    device_addnewgroup.ui \
    device_grouppage.ui \
    devicegrouprename.ui \
    historydatapage.ui \
    login_bar.ui \
    logmanager.ui \
    realtimemonitorpage.ui \
    registrationinterface.ui \
    serialsimulatordata.ui \
    useroperationinterface.ui \
    userregistermenu.ui \
    userreviseinfo.ui \
    userrevisepwd.ui \
    viewpersonalinformation.ui \
    widget.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    REC.qrc

DISTFILES += \
    QSS/style.qss
