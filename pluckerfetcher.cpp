#include "pluckerfetcher.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QProcess>
#include <QProcessEnvironment>
#include <QTemporaryDir>

namespace WildPalms::PluckerPlugin {

PluckerFetcher::PluckerFetcher(QObject *parent)
    : QObject(parent)
{
}

QString PluckerFetcher::resolveSpider() const
{
    if (!m_spiderOverride.isEmpty()) return m_spiderOverride;
#ifdef PLUCKER_DATA_DIR
    const QString dev = QStringLiteral(PLUCKER_DATA_DIR
                                        "/parser/PyPlucker/Spider.py");
    if (QFile::exists(dev)) return QFileInfo(dev).canonicalFilePath();
#endif
    const QString installed = QCoreApplication::applicationDirPath()
        + QStringLiteral("/../share/wildpalms/plucker/parser/PyPlucker/Spider.py");
    if (QFile::exists(installed)) return QFileInfo(installed).canonicalFilePath();
    return QString();
}

QString PluckerFetcher::resolvePython() const
{
    if (!m_pythonOverride.isEmpty()) return m_pythonOverride;
    for (const auto &name : {QStringLiteral("python3"), QStringLiteral("python")}) {
        QProcess probe;
        probe.start(name, {QStringLiteral("--version")});
        if (probe.waitForFinished(3000) && probe.exitCode() == 0) {
            return name;
        }
    }
    return QStringLiteral("python3");
}

PluckerFetcher::Result PluckerFetcher::fetch(const PluckerChannel &channel,
                                               int timeoutMs)
{
    Result result;
    result.docFile = pluckerSanitizeDocFile(channel.name);

    const QString spider = resolveSpider();
    if (spider.isEmpty()) {
        result.errorMessage = QStringLiteral("PyPlucker Spider.py not found");
        return result;
    }
    if (!QFile::exists(spider)) {
        result.errorMessage = QStringLiteral("Spider.py path does not exist: %1").arg(spider);
        return result;
    }

    QTemporaryDir tmpDir;
    QString outputDir = m_outputDirOverride.isEmpty()
                            ? tmpDir.path()
                            : m_outputDirOverride;
    if (!tmpDir.isValid() && m_outputDirOverride.isEmpty()) {
        result.errorMessage = QStringLiteral("Failed to create temp dir");
        return result;
    }
    QDir().mkpath(outputDir);

    QStringList args;
    args << spider;
    args << pluckerBuildCliArgs(channel, outputDir);

    QProcess proc;
    proc.setProcessChannelMode(QProcess::MergedChannels);

    QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
    env.insert(QStringLiteral("PYTHONPATH"),
               QFileInfo(spider).absolutePath() + QStringLiteral("/.."));
    proc.setProcessEnvironment(env);

    Q_EMIT progress(QStringLiteral("Spidering %1...").arg(channel.name));
    proc.start(resolvePython(), args);

    if (!proc.waitForFinished(timeoutMs)) {
        proc.kill();
        proc.waitForFinished(2000);
        result.errorMessage = QStringLiteral("Plucker timeout for %1").arg(channel.name);
        return result;
    }

    if (proc.exitCode() != 0) {
        const QString output = QString::fromUtf8(proc.readAll());
        result.errorMessage = QStringLiteral("Spider exit %1: %2")
            .arg(proc.exitCode()).arg(output.left(500));
        return result;
    }

    const QString pdbPath = QDir(outputDir).filePath(result.docFile + QStringLiteral(".pdb"));
    QFile pdb(pdbPath);
    if (!pdb.exists()) {
        result.errorMessage = QStringLiteral("Spider produced no .pdb at %1").arg(pdbPath);
        return result;
    }
    if (!pdb.open(QIODevice::ReadOnly)) {
        result.errorMessage = QStringLiteral("Failed to open produced .pdb: %1").arg(pdb.errorString());
        return result;
    }
    result.pdbBytes = pdb.readAll();
    result.success  = true;
    return result;
}

} // namespace WildPalms::PluckerPlugin
