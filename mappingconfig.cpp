#include "mappingconfig.h"

#include "operationrecorder.h"

#include <QRegularExpression>

namespace {

QString scrubOperationHistoryRegisterWriteText(QString s)
{
    const QString trimmed = s.trimmed();
    if (trimmed.isEmpty()) {
        return QString();
    }

    QString t = trimmed;
    static const QRegularExpression reWholeLineWriteAddr(
        QStringLiteral(R"(^\s*写入地址\d+.*$)"),
        QRegularExpression::DotMatchesEverythingOption);
    if (reWholeLineWriteAddr.match(t).hasMatch()) {
        return QString();
    }

    static const QRegularExpression reWholeLineBatch(
        QStringLiteral(R"(^\s*批量写入地址.*$)"),
        QRegularExpression::DotMatchesEverythingOption);
    if (reWholeLineBatch.match(t).hasMatch()) {
        return QString();
    }

    static const QRegularExpression reColonRegisterTail(
        QStringLiteral(R"([:：][^:：]*寄存器\s*\d+.*$)"),
        QRegularExpression::DotMatchesEverythingOption);
    t.remove(reColonRegisterTail);

    static const QRegularExpression reMainCtrlRegWrite(
        QStringLiteral(R"([，,][^，。\n]*寄存器\s*\d+[^，。\n]*写入[^，。\n]*)"));
    t.remove(reMainCtrlRegWrite);

    static const QRegularExpression reAddrWriteSeg(
        QStringLiteral(R"([,，]?\s*地址\s*\d+\s*写入[^，;；]*)"));
    t.remove(reAddrWriteSeg);

    static const QRegularExpression reArrowAddr(
        QStringLiteral(R"(\s*->\s*地址\s*\d+\s*写入[^，;；]*)"));
    t.remove(reArrowAddr);

    static const QRegularExpression reParenModbus(
        QStringLiteral(R"([（(][^）\n]*Modbus[^）\n]*[）)])"));
    t.remove(reParenModbus);

    static const QRegularExpression reReadValueParen(
        QStringLiteral(R"(（读值[:：]\s*[^）]+）)"));
    t.remove(reReadValueParen);

    static const QRegularExpression reMainRegNum(QStringLiteral(R"(主控寄存器\s*\d+)"));
    t.replace(reMainRegNum, QStringLiteral("主控"));

    t = t.trimmed();
    while (t.endsWith(QChar(0xFF1A)) || t.endsWith(QLatin1Char(':')) || t.endsWith(QLatin1Char(','))
           || t.endsWith(QChar(0xFF0C))) {
        t.chop(1);
        t = t.trimmed();
    }
    return t;
}

bool historyTextLooksLikeRegisterWriteDetail(const QString &s)
{
    if (s.contains(QStringLiteral("寄存器"))) {
        return true;
    }
    if (s.contains(QStringLiteral("写入地址"))) {
        return true;
    }
    if (s.contains(QStringLiteral("批量写入"))) {
        return true;
    }

    static const QRegularExpression reAddrWrite(QStringLiteral(R"(地址\s*\d+\s*写入)"));
    return reAddrWrite.match(s).hasMatch();
}

QVariant scrubHistoryValueVariant(const QVariant &v)
{
    if (!v.isValid()) {
        return v;
    }

    switch (static_cast<int>(v.type())) {
    case QVariant::Bool:
    case QVariant::Int:
    case QVariant::UInt:
    case QVariant::LongLong:
    case QVariant::ULongLong:
    case QVariant::Double:
        return v;
    default:
        break;
    }

    const QString raw = v.toString();
    if (raw.isEmpty()) {
        return v;
    }

    const QString out = scrubOperationHistoryRegisterWriteText(raw);
    if (out.trimmed().isEmpty()) {
        return QVariant();
    }
    return QVariant(out);
}

} // namespace

MappingConfig* MappingConfig::s_instance = nullptr;

MappingConfig::MappingConfig(QObject *parent)
    : QObject{parent}
{
    initDefaultMappings();
}
MappingConfig* MappingConfig::instance()
{
    if (!s_instance) {
        s_instance = new MappingConfig();
    }
    return s_instance;
}

void MappingConfig::initDefaultMappings()
{
    // ==================== 控件名称映射 ====================
    // 当前 624 主导航与页面切换
    m_controlNameMap["TBtn_PageNavMenu"] = "系统管理菜单";
    m_controlNameMap["TBtn_DeviceControlMenu"] = "设备控制菜单";
    m_controlNameMap["TBtn_ControlModeMenu"] = "控制模式菜单";
    m_controlNameMap["TBtn_PermissionPage"] = "权限页面";
    m_controlNameMap["TBtn_HistoryRecord"] = "操作记录";
    m_controlNameMap["TBtn_CraftPage"] = "工艺管理";
    m_controlNameMap["TBtn_FixtureControl"] = "夹具控制";
    m_controlNameMap["TBtn_TightenControl"] = "拧紧控制";
    m_controlNameMap["TBtn_ChassisControl"] = "底盘控制";
    m_controlNameMap["TBtn_SixAxies"] = "六自由度";
    m_controlNameMap["TBtn_Stepmove"] = "步进/点动";
    m_controlNameMap["TBtn_ControlMode"] = "示教/遥控控制模式";
    m_controlNameMap["TBtn_MoveMode"] = "手动/视觉模式";
    m_controlNameMap["TBtn_RemoveWarning"] = "消除报警";

    // 当前 624 滑块输入
    m_controlNameMap["TechSliderEdit_Robot_RobotSpeed"] = "机器人全局速度";
    m_controlNameMap["SEdit_AGV_MoveSpeed"] = "全向平台速度";
    m_controlNameMap["SEdit_AGV_Angle"] = "全向平台角度";

    // 当前 624 功能按钮
    m_controlNameMap["techBtn_spare_1"] = "备用按钮1";
    m_controlNameMap["techBtn_spare_2"] = "备用按钮2";
    m_controlNameMap["techBtn_resetSixAxies"] = "六自由度复位";
    m_controlNameMap["techBtn_AGV_OA"] = "AGV OA 按钮";
    m_controlNameMap["steeringModeSelector"] = "转向模式选择器";

    for (int i = 1; i <= 9; ++i) {
        m_controlNameMap[QString("techBtn_Craft_Plan_%1").arg(i)] =
            QString("工艺方案%1").arg(i);
    }
    m_controlNameMap["techBtn_Craft_SavePlan"] = "保存工艺方案";
    m_controlNameMap["techBtn_Craft_ExecutePlan"] = "执行工艺方案";

    // ==================== 操作类型映射 ====================
    m_operationMap["valueChanged"] = "值发生改变";
    m_operationMap["valueChangedWithRecord"] = "值调节";
    m_operationMap["clicked"] = "点击";
    m_operationMap["pressed"] = "按下";
    m_operationMap["released"] = "释放";
    m_operationMap["toggled"] = "切换状态";
    m_operationMap["login_attempt"] = "登录尝试";
    m_operationMap["login_success"] = "登录成功";
    m_operationMap["login_fail"] = "登录失败";
    m_operationMap["client_connected"] = "客户端连接";
    m_operationMap["client_disconnected"] = "客户端断开";
    m_operationMap["listening"] = "开启监听";
    m_operationMap["connected"] = "建立连接";
    m_operationMap["disconnected"] = "断开连接";
    m_operationMap["error"] = "错误";
    m_operationMap["force_control_toggled"] = "力控切换";
    m_operationMap["force_clear_pressed"] = "传感器清零";
    m_operationMap["mode_switch"] = "模式切换";
    m_operationMap["step_mode_changed"] = "步进模式变更";
    m_operationMap["step_move_start"] = "开始步进移动";
    m_operationMap["step_move_end"] = "结束步进移动";
    m_operationMap["external_motion_start"] = "外部运动触发";
    m_operationMap["external_motion_stop"] = "外部运动停止";
    m_operationMap["agv_external_motion_start"] = "AGV外部联动开始";
    m_operationMap["agv_external_motion_end"] = "AGV外部联动结束";
    m_operationMap["clear_alarm"] = "清除报警";
    m_operationMap["logout"] = "注销";
    m_operationMap["oa_mode_changed"] = "避障模式变更";
    m_operationMap["steering_mode_changed"] = "转向模式变更";
    m_operationMap["unknown"] = "未知状态";
    m_operationMap["mode_changed"] = "运行模式已变更";
    m_operationMap["move_speed_changed"] = "运动速度已调整";
    m_operationMap["angle_changed"] = "角度已调整";
    m_operationMap["报警触发"] = "报警触发";
    m_operationMap["报警解除"] = "报警解除";
    m_operationMap["互锁触发"] = "互锁激活";
    m_operationMap["互锁解除"] = "互锁解除";
    m_operationMap["限制触发"] = "限制触发";
    m_operationMap["限制解除"] = "限制解除";
    m_operationMap["切换开始"] = "切换开始";
    m_operationMap["切换完成"] = "切换完成";
    m_operationMap["状态变化"] = "设备状态更新";
    m_operationMap["用户确认"] = "用户已确认";

    // ==================== 控件类型映射 ====================
    m_controlTypeMap["TechSliderEdit"] = "滑块控件";
    m_controlTypeMap["TechPushButton"] = "科技按钮";
    m_controlTypeMap["QPushButton"] = "普通按钮";
    m_controlTypeMap["QToolButton"] = "工具按钮";
    m_controlTypeMap["QLineEdit"] = "输入框";
    m_controlTypeMap["LoginAttempt"] = "登录尝试";
    m_controlTypeMap["LoginSuccess"] = "登录成功";
    m_controlTypeMap["LoginFail"] = "登录失败";
    m_controlTypeMap["Network"] = "网络";
    m_controlTypeMap["EnableButton"] = "使能按钮";
    m_controlTypeMap["StepMove"] = "步进运动";
    m_controlTypeMap["ModbusTCP"] = "Modbus连接";
    m_controlTypeMap["ForceClear"] = "力控清零";
    m_controlTypeMap["Logout"] = "注销";
    m_controlTypeMap["MatrixKey"] = "物理按键";
    m_controlTypeMap["提示窗口"] = "系统弹窗";
    m_controlTypeMap["互锁监控"] = "互锁系统";
    m_controlTypeMap["限位监控"] = "限位系统";
    m_controlTypeMap["模式控制"] = "底盘模式";

    // ==================== 值映射 ====================
    m_valueMap["true"] = "开启/激活";
    m_valueMap["false"] = "关闭/释放";
    m_valueMap["Host unreachable"] = "无法连接主机";
    m_valueMap["Connection refused"] = "连接被拒绝";
    m_valueMap["Socket timeout"] = "连接超时";
    m_valueMap["Unknown error"] = "未知错误";
    m_valueMap["Network unreachable"] = "网络不可达";
    m_valueMap["The remote host closed the connection"] = "远端连接已关闭";
    m_valueMap["主页"] = "返回主页";
    m_valueMap["伸缩臂"] = "伸缩臂页面";
    m_valueMap["回转升降"] = "回转升降页面";
    m_valueMap["EOAT控制"] = "末端执行器页面";
    m_valueMap["AGV控制"] = "AGV页面";

    // ==================== 常用按钮/控件映射补充（避免显示英文对象名） ====================
    m_controlNameMap["loginButton"] = "登录按钮";
    m_controlNameMap["logoutButton"] = "注销按钮";
    m_controlNameMap["recordClearBtn"] = "清空记录按钮";
    m_controlNameMap["recordSaveBtn"] = "保存记录按钮";
    m_controlNameMap["recordExportBtn"] = "导出报告按钮";
    m_controlNameMap["recordRefreshBtn"] = "刷新按钮";
    m_controlNameMap["recordBackBtn"] = "返回按钮";
    m_controlNameMap["sendAllRecordsBtn"] = "一键发送按钮";
    m_controlNameMap["tcpTransmissionCheck"] = "TCP传输开关";
    m_controlNameMap["filterCombo"] = "筛选下拉框";
    m_controlNameMap["recordDisplay"] = "记录显示区";
    m_controlNameMap["totalStats"] = "总记录";
    m_controlNameMap["todayStats"] = "今日记录";
    m_controlNameMap["sliderStats"] = "滑块计数";
    m_controlNameMap["buttonStats"] = "按钮计数";
    m_controlNameMap["toolButtonStats"] = "工具按钮计数";
    m_controlNameMap["passwordEdit"] = "密码输入框";
    m_controlNameMap["TCP接收器"] = "TCP服务";
    m_controlNameMap["AGV Modbus连接"] = "AGV通讯";
    m_controlNameMap["Modbus连接"] = "主系统通讯";
    m_controlNameMap["主控限位提示"] = "限位报警窗口";
    m_controlNameMap["正限位报警"] = "正向限位";
    m_controlNameMap["负限位报警"] = "负向限位";

    // ==================== 页面名称映射 ====================
    // 使用页面索引作为key
    m_pageNameMap["0"] = "首页/控制";
    m_pageNameMap["1"] = "回转升降控制";
    m_pageNameMap["2"] = "伸缩臂控制";
    m_pageNameMap["3"] = "末端执行器控制";
    m_pageNameMap["4"] = "AGV小车控制";
    m_pageNameMap["5"] = "管理员验证";
    m_pageNameMap["6"] = "操作记录查看";

    // 也可以使用页面对象名作为key
    m_pageNameMap["softwareParamPage"] = "软件参数页面";
    m_pageNameMap["verticalSupportPage"] = "回转升降控制";
    m_pageNameMap["系统"] = "系统设置";
    m_pageNameMap["AGV控制"] = "AGV控制中心";
    m_pageNameMap["操作记录"] = "历史操作记录";
    m_pageNameMap["页面0"] = "控制主页";
    m_pageNameMap["未知页面"] = "通用/导航";
    m_pageNameMap["权限验证"] = "权限登录";
    // ... 其他页面
}

QString MappingConfig::mapControlName(const QString &objectName) const
{
    QString name = objectName;

    // 先查找精确匹配
    if (m_controlNameMap.contains(objectName)) {
        name = m_controlNameMap[objectName];
    } else if (objectName.contains("steeringModeSelector")) {
        name = "转向模式选择器";
    } else if (objectName.startsWith("VeSupSec_")) {
        name = QString("回转升降模块-%1").arg(objectName);
    } else if (objectName.startsWith("HoSupSec_")) {
        name = QString("伸缩臂模块-%1").arg(objectName);
    } else if (objectName.startsWith("EOAT_")) {
        name = QString("末端执行器-%1").arg(objectName);
    } else if (objectName.startsWith("AGV_")) {
        name = QString("AGV小车-%1").arg(objectName);
    }

    name.remove("按钮");
    return name;
}

QString MappingConfig::mapOperation(const QString &operation) const
{
    return m_operationMap.value(operation, operation);
}

QString MappingConfig::mapControlType(const QString &controlType) const
{
    return m_controlTypeMap.value(controlType, controlType);
}

QString MappingConfig::mapPageName(const QString &pageKey) const
{
    return m_pageNameMap.value(pageKey, pageKey);
}

QString MappingConfig::mapValue(const QString &value) const
{
    const QString trimmed = value.trimmed();
    const QString lower = trimmed.toLower();

    if (lower == QLatin1String("true")) {
        return m_valueMap.value(QStringLiteral("true"), trimmed);
    }
    if (lower == QLatin1String("false")) {
        return m_valueMap.value(QStringLiteral("false"), trimmed);
    }

    if (m_valueMap.contains(trimmed)) {
        return m_valueMap[trimmed];
    }
    
    // 支持模糊匹配
    if (trimmed.contains(QLatin1String("Host unreachable"))) {
        return "主机不可达 (AGV失联)";
    }
    
    return value;
}

QVariant MappingConfig::mapVariantForDisplay(const QVariant &value) const
{
    if (!value.isValid()) {
        return value;
    }

    switch (static_cast<int>(value.type())) {
    case QVariant::Bool:
        return mapValue(value.toBool() ? QStringLiteral("true") : QStringLiteral("false"));
    case QVariant::Int:
    case QVariant::UInt:
    case QVariant::LongLong:
    case QVariant::ULongLong:
    case QVariant::Double:
        return value;
    default:
        return mapValue(value.toString());
    }
}

void MappingConfig::normalizeOperationRecord(OperationRecord &record) const
{
    const QString originalControlName = record.controlName;

    record.pageName = mapPageName(record.pageName);
    record.controlName = mapControlName(record.controlName);
    record.operation = mapOperation(record.operation);
    record.controlType = mapControlType(record.controlType);
    record.oldValue = mapVariantForDisplay(record.oldValue);
    record.newValue = mapVariantForDisplay(record.newValue);

    // 页面/模式切换类记录把目标页揉进操作文案，避免“控件 -> 点击 -> 值”的机械表达。
    if (record.controlName.contains("切换") && !record.newValue.toString().isEmpty()) {
        record.operation = QString("切换到%1").arg(record.newValue.toString());
        record.oldValue = QVariant();
        record.newValue = QVariant();
    }

    const bool isSelector = originalControlName.contains("groupBox") ||
                            originalControlName.contains("steeringModeSelector") ||
                            originalControlName.contains("Btn_Switch");
    if (isSelector && record.newValue.toString() == mapValue("false")) {
        record.controlName.clear();
        record.operation = "IGNORE_LOG";
    }

    record.oldValue = scrubHistoryValueVariant(record.oldValue);
    record.newValue = scrubHistoryValueVariant(record.newValue);

    if (historyTextLooksLikeRegisterWriteDetail(record.operation)) {
        const QString op = scrubOperationHistoryRegisterWriteText(record.operation);
        record.operation = op.trimmed().isEmpty() ? QString() : op;
    }
    if (historyTextLooksLikeRegisterWriteDetail(record.controlName)) {
        const QString cn = scrubOperationHistoryRegisterWriteText(record.controlName);
        if (!cn.trimmed().isEmpty()) {
            record.controlName = cn;
        }
    }
}

void MappingConfig::addControlMapping(const QString &objectName, const QString &displayName)
{
    m_controlNameMap[objectName] = displayName;
}

void MappingConfig::addOperationMapping(const QString &operation, const QString &displayText)
{
    m_operationMap[operation] = displayText;
}

void MappingConfig::addControlTypeMapping(const QString &controlType, const QString &displayText)
{
    m_controlTypeMap[controlType] = displayText;
}
