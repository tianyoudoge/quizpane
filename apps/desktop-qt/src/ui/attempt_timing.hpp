#pragma once

#include <QHash>
#include <QJsonArray>
#include <QJsonObject>
#include <QStringList>
#include <QVector>

namespace quizpane {

// The attempt order, not the printed question number, identifies a time slot.
// Preserve fractions of a second across visits and round only for display/RPC.
struct AttemptTiming {
    QVector<qint64> questionMs;
    QStringList modules;
    QHash<QString, qint64> moduleMs;
    qint64 totalMs = 0;

    void reset(const QJsonArray& questions, const QString& title,
               const QVector<qint64>& savedMs = {}, const QStringList& savedModules = {}) {
        *this = {};
        questionMs.resize(questions.size());
        for (int i = 0; i < questions.size(); ++i) {
            QString name = savedModules.value(i).trimmed();
            if (name.isEmpty())
                name = questions.at(i).toObject().value("sourceSectionTitle").toString().trimmed();
            if (name.isEmpty()) name = title.trimmed();
            modules.append(name.isEmpty() ? QStringLiteral("本次练习") : name);
            add(i, savedMs.value(i));
        }
    }

    void add(int index, qint64 ms) {
        if (ms <= 0 || index < 0 || index >= questionMs.size()) return;
        questionMs[index] += ms;
        moduleMs[modules.at(index)] += ms;
        totalMs += ms;
    }

    void assignModule(int first, int last, const QString& name) {
        const QString trimmed = name.trimmed();
        if (trimmed.isEmpty() || first < 0 || last >= modules.size()) return;
        for (int i = first; i <= last; ++i) {
            moduleMs[modules.at(i)] -= questionMs.at(i);
            modules[i] = trimmed;
            moduleMs[trimmed] += questionMs.at(i);
        }
    }

    static QString format(qint64 ms) {
        const qint64 seconds = ms / 1000;
        const QString mmss = QStringLiteral("%1:%2")
            .arg(seconds / 60 % 60, 2, 10, QLatin1Char('0'))
            .arg(seconds % 60, 2, 10, QLatin1Char('0'));
        return seconds < 3600 ? mmss : QString::number(seconds / 3600) + QLatin1Char(':') + mmss;
    }
};

}  // namespace quizpane
