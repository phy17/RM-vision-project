# Git 操作指南

## 量化指标 1.2 要求
- ✅ 提交 (commit)
- ✅ 拉取 (pull)
- ✅ 创建分支 (branch)
- ✅ 合并分支 (merge)
- ✅ 优化 git 文件系统 (gc)
- ✅ 链接远程库 (remote)

---

## 一、初始配置（只需执行一次）

```bash
# 设置用户名和邮箱
git config --global user.name "你的名字"
git config --global user.email "你的邮箱@example.com"

# 查看配置
git config --list
```

---

## 二、基本操作

### 2.1 初始化仓库
```bash
# 方式1：在现有项目中初始化
cd /你的项目目录
git init

# 方式2：克隆远程仓库
git clone https://github.com/用户名/仓库名.git
```

### 2.2 查看状态
```bash
git status          # 查看当前状态
git status -s       # 简洁模式
```

### 2.3 添加文件到暂存区
```bash
git add 文件名       # 添加单个文件
git add .           # 添加所有修改的文件
git add *.cpp       # 添加所有 .cpp 文件
```

### 2.4 提交更改
```bash
git commit -m "提交说明"

# 添加并提交（跳过 git add）
git commit -am "提交说明"
```

### 2.5 查看历史
```bash
git log                    # 详细日志
git log --oneline          # 简洁一行显示
git log --oneline -10      # 只显示最近10条
git log --graph            # 图形化显示分支
```

---

## 三、分支操作

### 3.1 查看分支
```bash
git branch          # 查看本地分支
git branch -a       # 查看所有分支（包括远程）
```

### 3.2 创建分支
```bash
git branch 新分支名              # 创建分支
git checkout -b 新分支名         # 创建并切换到新分支
```

### 3.3 切换分支
```bash
git checkout 分支名
git switch 分支名    # Git 2.23+ 新命令
```

### 3.4 合并分支
```bash
# 先切换到目标分支（比如 main）
git checkout main

# 合并其他分支到当前分支
git merge 要合并的分支名
```

### 3.5 删除分支
```bash
git branch -d 分支名    # 删除已合并的分支
git branch -D 分支名    # 强制删除分支
```

---

## 四、远程仓库操作

### 4.1 添加远程仓库
```bash
# 添加远程仓库（origin 是默认名称）
git remote add origin https://github.com/用户名/仓库名.git

# 查看远程仓库
git remote -v
```

### 4.2 推送代码
```bash
# 首次推送（设置上游分支）
git push -u origin main

# 之后推送
git push
```

### 4.3 拉取代码
```bash
git pull                    # 拉取并合并
git fetch                   # 只拉取不合并
git pull origin main        # 指定拉取的远程和分支
```

---

## 五、优化 Git 文件系统

### 5.1 垃圾回收
```bash
git gc                      # 清理不必要的文件，优化本地仓库
git gc --aggressive         # 更彻底的优化（耗时较长）
```

### 5.2 清理未跟踪文件
```bash
git clean -n                # 预览将被删除的文件
git clean -f                # 删除未跟踪的文件
git clean -fd               # 删除未跟踪的文件和目录
```

### 5.3 压缩历史
```bash
git repack -a -d            # 重新打包对象
```

---

## 六、实战练习

### 练习1：基本流程
```bash
# 1. 进入项目目录
cd /Users/phy/Vision_Project-main

# 2. 查看状态
git status

# 3. 创建一个测试文件
echo "测试内容" > test.txt

# 4. 添加并提交
git add test.txt
git commit -m "添加测试文件"

# 5. 查看日志
git log --oneline -5
```

### 练习2：分支操作
```bash
# 1. 创建功能分支
git checkout -b feature/multithread

# 2. 做一些修改...

# 3. 提交
git add .
git commit -m "添加多线程功能"

# 4. 切回主分支
git checkout main

# 5. 合并
git merge feature/multithread

# 6. 删除功能分支
git branch -d feature/multithread
```

---

## 七、常见问题

### Q1: 撤销修改
```bash
git checkout -- 文件名      # 撤销工作区修改
git reset HEAD 文件名       # 撤销暂存区修改
git reset --hard HEAD^      # 撤销最近一次提交
```

### Q2: 解决冲突
```bash
# 1. 合并时出现冲突
git merge 分支名

# 2. 手动编辑冲突文件，删除 <<<<<<< ======= >>>>>>> 标记

# 3. 添加并提交
git add .
git commit -m "解决冲突"
```

### Q3: 查看某个文件的修改历史
```bash
git log --follow -p 文件名
```
