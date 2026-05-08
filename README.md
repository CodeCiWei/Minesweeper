# 前言
本人目前正在学习Qt的开发，仅通过此游戏作为练手项目，在此记录，代码中仍有许多不足之处敬请谅解。
此项目主要使用到Qt中的Model/View架构。先展示一下最终效果图：
![image](https://img2024.cnblogs.com/blog/3772544/202605/3772544-20260508103321586-1446580193.png)
# 开发思路
由于表格天然对应扫雷的格子，所以采用`QAbstractTableModel`和`QTableView`来实现，并通过代理`QStyledItemDelegate`来自定义格子样式。
# 项目结构
![image](https://img2024.cnblogs.com/blog/3772544/202605/3772544-20260508104850125-321948285.png)
