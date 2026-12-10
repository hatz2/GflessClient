#ifndef SERVERSELECTION_H
#define SERVERSELECTION_H

#include <QComboBox>
#include <QCoreApplication>
#include <QStringList>

namespace ServerSelection
{
    constexpr int indexCount = 4;

    inline QString indexLabel(int index)
    {
        return QCoreApplication::translate("ServerSelection", "Server %1").arg(index + 1);
    }

    inline void populateComboBox(QComboBox &combo)
    {
        const QStringList names{
            QStringLiteral("Dragonveil"),
            QStringLiteral("FrostTale"),
            QStringLiteral("NosFire"),
            QStringLiteral("NosVersary"),
            QStringLiteral("Undercity")
        };

        for (const auto &name : names)
            combo.addItem(name, name);

        combo.insertSeparator(combo.count());
        for (int index = 0; index < indexCount; ++index)
            combo.addItem(indexLabel(index), QString::number(index));

        combo.setCurrentIndex(-1);
    }
}

#endif // SERVERSELECTION_H
