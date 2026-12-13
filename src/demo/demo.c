/*
 * @Author: Renascent Adore lizaterop@gmail.com
 * @Date: 2026-11
 * @LastEditors: Renascent Adore lizaterop@gmail.com
 * @LastEditTime: 2026-12
 * @Description: 水晶簇插件官方演示宿主
 * Copyright (c) 2026 by lizaterop@gmail.com, All Rights Reserved.
 */

#include "demo_header.h"

int main(int argc, char **argv)
{
    CC_UNUSED(argc);

    CCPLUGIN plugin = cc_plugin_import("demo_plugin.plg", argv[0], NULL);
    if (!plugin)
    {
        color_print(
            CC_TEXT_COLOR(CC_RED, CC_DEFAULT)
            "演示插件加载失败。\n"
        );
        return 1;
    }

    CCPLUGININFO info = cc_plugin_info(plugin);
    color_print(
        CC_TEXT_COLOR(CC_CYAN, CC_DEFAULT)
        "已加载插件：%s v%llu.%llu.%llu\n",
        info.plugin_name,
        info.plugin_ver_major,
        info.plugin_ver_minor,
        info.plugin_ver_build
    );

    CCUINT32 count = 0;
    if (DemoGreet(plugin, "CrystalClusters", &count) != CC_PLUGIN_OK ||
        DemoGreet(plugin, "Mod Loader", &count) != CC_PLUGIN_OK
    )
    {
        color_print(
            CC_TEXT_COLOR(CC_RED, CC_DEFAULT)
            "演示插件接口调用失败。\n"
        );
        cc_plugin_release(plugin);
        return 1;
    }

    cc_plugin_release(plugin);
    return 0;
}
