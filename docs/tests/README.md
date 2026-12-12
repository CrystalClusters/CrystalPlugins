# 插件协议测试

本目录描述插件协议测试的组织方式、执行方式和用例映射。

测试只覆盖 `CrystalPlugins` 提供的加载、接口调用、释放和热重载协议。测试插件是协议 fixture，不是正式业务插件，也不代表未来插件应实现的功能。

接口注册校验只在导入时执行。热重载测试中的 `lifecycle_v1` 与 `lifecycle_v2` 保持接口组、索引和上下文布局兼容；插件私有状态是否能够迁移由 `plugin_move` 自行判断。

## 目录

| 路径 | 职责 |
| --- | --- |
| `src/test/runner/` | 测试入口、断言和结果统计 |
| `src/test/cases/` | 按协议分组组织的测试用例 |
| `src/test/plugins/` | 独立编译为 `.plg` 的 fixture 插件 |
| `src/test/support/` | 插件路径、公共调用和 fixture ABI |
| `CCMake/build_files/test/` | 测试程序与测试插件构建脚本 |
| `test.bat` / `test.sh` | 独立测试执行入口 |

## 构建

测试构建属于正常构建流程，不需要单独运行构建脚本：

```bat
build.bat
```

```bash
bash build.sh
```

主要产物：

```text
out/<平台>_bin/
├── CrystalPluginsTest(.exe)
└── test_plugins/
    ├── lifecycle_v1.plg
    ├── lifecycle_v2.plg
    ├── future_v9.plg
    ├── restricted.plg
    ├── no_move.plg
    ├── move_fail.plg
    ├── missing_clear.plg
    ├── invalid_api.plg
    └── dependent.plg
```

## 执行

```bat
test.bat
test.bat ALL
test.bat IMPORT
test.bat DISPATCH
test.bat DEPENDENCY
test.bat RELEASE
test.bat RELOAD
test.bat CONCURRENCY
test.bat INVALID
```

```bash
bash test.sh
bash test.sh ALL
bash test.sh IMPORT
bash test.sh DISPATCH
bash test.sh DEPENDENCY
bash test.sh RELEASE
bash test.sh RELOAD
bash test.sh CONCURRENCY
bash test.sh INVALID
```

执行脚本只运行已经构建的测试程序，不负责编译。全部检查通过时返回 `0`，存在失败或参数错误时返回非零值。

## 测试插件

| 插件 | 用途 |
| --- | --- |
| `lifecycle_v1` | 正常初始化、状态登记和接口调用 |
| `lifecycle_v2` | 模拟插件更新，接管 v1 状态并替换接口行为 |
| `future_v9` | 提供 v2 无法识别的旧状态版本 |
| `restricted` | 接口组声明 `prop = 1` |
| `no_move` | 不导出 `plugin_move` |
| `move_fail` | 状态迁移返回失败 |
| `missing_clear` | 不导出 `plugin_clear` |
| `invalid_api` | 注册无效接口表 |
| `dependent` | 通过注入服务表调用依赖插件 |

所有插件由 [protocol_plugin.c](../../src/test/plugins/protocol_plugin.c) 使用不同编译参数生成。插件源码根和测试程序源码根完全隔离，不会把 fixture 插件链接进测试程序。

## 用例

逐用例说明见 [插件协议用例](plugin_protocol.md)。
