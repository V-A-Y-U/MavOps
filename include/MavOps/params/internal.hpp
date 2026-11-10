#pragma once

#include <MavOps/params/params.hpp>
#include <mavsdk/plugins/param/param.hpp>

#include <algorithm>
#include <memory>
#include <string>
#include <thread>
#include <unordered_set>
#include <vector>

#include <QCoreApplication>
#include <QDebug>
#include <QMetaObject>
#include <QPointer>
#include <QTimer>
#include <QVariant>
#include <QVariantList>
#include <QVariantMap>

struct ParamContext {
    std::shared_ptr<System> system{nullptr};
    std::shared_ptr<Param> paramPlugin{nullptr};
    QPointer<QObject> target{nullptr};
    std::vector<ParamItem> params{};
    bool isLoading{false};
    bool hasRealParams{false};
    QString statusText{QStringLiteral("Ready")};
    QTimer *syncTimer{nullptr};
};

ParamContext &get_param_context();

QObject *find_param_view(QObject *root);
void update_param_property(const char *name, const QVariant &value);
void sync_param_list();

void load_sample_params(std::vector<ParamItem> &out);
bool is_curated_fc_param(const std::string &name);

void fetch_fc_params_async();
