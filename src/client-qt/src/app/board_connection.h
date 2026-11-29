#pragma once

#include <QObject>
#include <QProcess>
#include <QTcpSocket>
#include <QTimer>
#include <QJsonObject>
#include "net/frame_buffer.h"

// 管理现有 Console 进程，不在聊天客户端重做 VVOS 解码或 PPM 判定。
class BoardConnection : public QObject {
    Q_OBJECT
public:
    struct AiProfile {
        QString provider, endpoint, model, key, reasoningEffort;
        qint64 verifiedAt = 0;
    };
    static constexpr int AiProfileCount = 3;
    struct Config {
        bool autoStart = false;
        quint16 listenPort = 9000;
        QString serverHost = "127.0.0.1";
        quint16 serverPort = 12346;
        int target = 0;
        int groupId = 0;
        int accountId = 0;
        QString password;
        int gptAccountId = 0;
        QString gptPassword;
        int claudeAccountId = 0;
        QString claudePassword;
        QString consolePath;
        QString voiceProvider="auto";
        bool logEnabled = false;
        QString logPort = "COM3";
        bool aiEnabled = false;
        QString aiProvider = "anthropic";
        QString aiEndpoint, aiModel, aiKey, aiReasoningEffort;
        int aiMaxTokens=1200,aiTimeoutSeconds=45,aiDailyLimit=100,aiIntervalSeconds=2,aiConcurrency=4;
    };
    explicit BoardConnection(QObject* parent = nullptr, const QString& profileDir = {});
    ~BoardConnection() override;
    const Config& config() const { return cfg_; }
    void configure(const Config& config);
    AiProfile aiProfile(int slot, bool verified = false) const;
    bool saveAiProfile(int slot, const AiProfile& profile, bool verified = false);
    void applyPrimaryAiProfile(const AiProfile& profile);
    void applySecondaryAiProfile(int slot);
    static QString aiProfileName(int slot);
    void start();
    void stop();
    void setDefaultRecipient(int uid);
    bool running() const { return proc_.state() != QProcess::NotRunning || registering_; }
    QString state() const { return state_; }
    QJsonObject snapshot() const;
    QString profileDirectory() const { return profileDir_; }
    bool navigate(const QString& action,QString* requestId=nullptr);
    bool setLogCapture(bool enabled,const QString& port);
    void applyPreferences();
    bool setVoiceProvider(const QString& provider);
    bool localVoiceAvailable() const;
    QJsonObject logSnapshot() const { return logSnapshot_; }
signals:
    void changed();
    void accountChanged(int uid);
    void logsChanged();
private:
    void migrateAiProfiles();
    void saveConfig();
    void launchConsole();
    void readRegistration();
    void pollStatus();
    void pollLogs();
    void setState(const QString& state);
    Config cfg_;
    QString profileDir_;
    QString state_ = "未启动";
    QJsonObject status_;
    QJsonObject logSnapshot_;
    qint64 logUpdated_ = 0;
    qint64 logFileModified_ = 0;
    QProcess proc_;
    QTcpSocket registration_;
    FrameBuffer registrationFrames_;
    QTimer registrationTimeout_;
    QTimer poll_;
    QTimer logPoll_;
    bool registering_ = false;
    bool stopping_ = false;
    bool wantRunning_=false,defaultPageApplied_=false;
};
