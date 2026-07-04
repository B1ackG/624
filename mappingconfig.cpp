#include "mappingconfig.h"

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
    m_controlNameMap["TBtn_MoveMode"] = "坐标/关节模式";
    m_controlNameMap["TBtn_RemoveWarning"] = "消除报警";

    // 当前 624 滑块输入
    m_controlNameMap["TechSliderEdit_Robot_RobotSpeed"] = "机器人全局速度";
    m_controlNameMap["SEdit_AGV_MoveSpeed"] = "全向平台速度";
    m_controlNameMap["SEdit_AGV_Angle"] = "全向平台角度";

    // 当前 624 功能按钮
    m_controlNameMap["techBtn_spare_1"] = "备用按钮1";
    m_controlNameMap["techBtn_spare_2"] = "备用按钮2";
    m_controlNameMap["techBtn_resetSixAxies"] = "六自由度复位";
    m_controlNameMap["steeringModeSelector"] = "转向模式选择器";

    for (int i = 1; i <= 9; ++i) {
        m_controlNameMap[QString("techBtn_Craft_Plan_%1").arg(i)] =
            QString("工艺方案%1").arg(i);
    }
    m_controlNameMap["techBtn_Craft_SavePlan"] = "保存工艺方案";
    m_controlNameMap["techBtn_Craft_ExecutePlan"] = "执行工艺方案";

    // 步进目标选择
    m_controlNameMap["btnStepTargetAxis1"] = "步进目标 J1";
    m_controlNameMap["btnStepTargetAxis2"] = "步进目标 J2";
    m_controlNameMap["btnStepTargetAxis3"] = "步进目标 J3";
    m_controlNameMap["btnStepTargetAxis4"] = "步进目标 J4";
    m_controlNameMap["btnStepTargetAgv"] = "步进目标 AGV";
    for (int i = 1; i <= 7; ++i) {
        m_controlNameMap[QString("btnStepTargetSixAxis%1").arg(i)] =
            QString("六自由度步进目标 %1").arg(i);
    }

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
    m_operationMap["error"] = "错误";
    m_operationMap["force_control_toggled"] = "力控切换";
    m_operationMap["force_clear_pressed"] = "传感器清零";
    m_operationMap["mode_switch"] = "模式切换";
    m_operationMap["step_mode_changed"] = "步进模式变更";
    m_operationMap["step_move_start"] = "开始步进移动";
    m_operationMap["step_move_end"] = "结束步进移动";
    m_operationMap["logout"] = "注销";
    m_operationMap["oa_mode_changed"] = "避障模式变更";
    m_operationMap["steering_mode_changed"] = "转向模式变更";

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

    // ==================== 值映射 ====================
    m_valueMap["true"] = "开启/激活";
    m_valueMap["false"] = "关闭/释放";
    m_valueMap["Host unreachable"] = "无法连接主机";
    m_valueMap["Connection refused"] = "连接被拒绝";
    m_valueMap["Socket timeout"] = "连接超时";
    m_valueMap["Unknown error"] = "未知错误";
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
    // 先查找精确匹配
    if (m_controlNameMap.contains(objectName)) {
        return m_controlNameMap[objectName];
    }
    
    // 特殊情况：包含 "steeringModeSelector" 的映射
    if (objectName.contains("steeringModeSelector")) {
        return "转向模式选择器";
    }

    // 如果没有精确匹配，尝试部分匹配（按前缀）
    // 例如：所有 VeSupSec 开头的控件都显示为"回转升降"
    if (objectName.startsWith("VeSupSec_")) {
        return QString("回转升降模块-%1").arg(objectName);
    }
    if (objectName.startsWith("HoSupSec_")) {
        return QString("伸缩臂模块-%1").arg(objectName);
    }
    if (objectName.startsWith("EOAT_")) {
        return QString("末端执行器-%1").arg(objectName);
    }
    if (objectName.startsWith("AGV_")) {
        return QString("AGV小车-%1").arg(objectName);
    }

    // ==================== 动态词条处理 ====================
    // 如果 newValue 包含 "Host unreachable" 等英文错误，这里无法直接在 mapControlName 处理，
    // 因为这是值，不是控件名或操作名。
    // 如果需要翻译 newValue，通常应在 UI 显示层的业务逻辑中进行。

    // 如果还是没有匹配，返回原始名称
    return objectName;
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
    if (m_valueMap.contains(value)) {
        return m_valueMap[value];
    }
    
    // 支持模糊匹配
    if (value.contains("Host unreachable")) {
        return "主机不可达 (AGV失联)";
    }
    
    return value;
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
