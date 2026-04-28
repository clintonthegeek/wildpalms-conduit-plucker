#ifndef PLUCKERFETCHER_H
#define PLUCKERFETCHER_H

#include <QByteArray>
#include <QObject>
#include <QString>

#include "pluckerchannel.h"

namespace WildPalms::PluckerPlugin {

class PluckerFetcher : public QObject
{
    Q_OBJECT
public:
    struct Result {
        bool       success = false;
        QString    errorMessage;
        QByteArray pdbBytes;
        QString    docFile;
    };

    explicit PluckerFetcher(QObject *parent = nullptr);
    virtual ~PluckerFetcher() = default;

    /// Synchronous. Spawns python3 + Spider.py with channel-derived
    /// CLI args, awaits completion (up to timeoutMs), reads back the
    /// produced `<docFile>.pdb` from a fresh QTemporaryDir.
    /// Virtual so tests can substitute a no-subprocess fake.
    virtual Result fetch(const PluckerChannel &channel, int timeoutMs = 300000);

    void setSpiderScriptPath(const QString &absPath)        { m_spiderOverride = absPath; }
    void setPythonExecutable(const QString &execName)       { m_pythonOverride = execName; }
    void setOutputDirectoryOverride(const QString &dir)     { m_outputDirOverride = dir; }

Q_SIGNALS:
    void progress(const QString &message);

private:
    QString resolveSpider() const;
    QString resolvePython() const;

    QString m_spiderOverride;
    QString m_pythonOverride;
    QString m_outputDirOverride;
};

} // namespace WildPalms::PluckerPlugin

#endif // PLUCKERFETCHER_H
