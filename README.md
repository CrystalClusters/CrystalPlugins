# CrystalPlugins

插件体系，亦是水晶簇引擎

## 构建前准备

> Crystal Cluster体系的软件，大部分自带工具链环境

本项目的工具链依赖下载地址：

[百度网盘](https://pan.baidu.com/s/5WPi94jXf8ajy7JjkgtJmQQ)

**使用说明：**

从网盘中下载对应平台、架构的压缩包（.zip），放到项目根目录，就地解压即可。

## 依赖项

[CCMake](https://github.com/CrystalClusters/CCMake)
[CrystalStd](https://github.com/CrystalClusters/CrystalStd)

上述两个依赖项均为Crystal Clusters组织内项目：
[CrystalClusters](https://github.com/CrystalClusters)

> CCMake的使用说明请参阅对应仓库内的文档。

## 水晶簇插件协议

见文档：[水晶簇插件协议](docs/水晶簇插件协议.md)

## 代码编写规范

参照：[代码编写规范](https://github.com/CrystalClusters/CrystalStd/blob/main/docs/%E4%BB%A3%E7%A0%81%E9%A3%8E%E6%A0%BC%E6%8C%87%E5%8D%97.md)

## 测试

测试构建包含在正常构建流程中：

```bat
build.bat
test.bat
test.bat RELOAD
```

```bash
bash build.sh
bash test.sh
bash test.sh RELOAD
```

测试覆盖插件协议本身，不覆盖后续业务插件。用例与目录说明见 [测试文档](docs/tests/README.md)。
