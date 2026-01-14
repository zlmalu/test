# 前端面试题集合

## 目录
1. [JavaScript 基础](#javascript-基础)
2. [CSS 相关](#css-相关)
3. [HTML 相关](#html-相关)
4. [React 框架](#react-框架)
5. [Vue 框架](#vue-框架)
6. [网络与性能优化](#网络与性能优化)
7. [手写代码题](#手写代码题)

---

## JavaScript 基础

### 1. 什么是闭包？请举例说明

**答案：**
闭包是指一个函数能够访问其词法作用域外部的变量。当一个内部函数被保存到外部时，就形成了闭包。

```javascript
function createCounter() {
    let count = 0;
    return function() {
        count++;
        return count;
    };
}

const counter = createCounter();
console.log(counter()); // 1
console.log(counter()); // 2
console.log(counter()); // 3
```

**闭包的应用场景：**
- 数据封装和私有变量
- 函数柯里化
- 模块模式

---

### 2. 解释 JavaScript 的事件循环（Event Loop）

**答案：**
事件循环是 JavaScript 实现异步操作的核心机制。

```javascript
console.log('1'); // 同步任务

setTimeout(() => {
    console.log('2'); // 宏任务
}, 0);

Promise.resolve().then(() => {
    console.log('3'); // 微任务
});

console.log('4'); // 同步任务

// 输出顺序：1, 4, 3, 2
```

**执行顺序：**
1. 执行同步代码（主线程）
2. 执行微任务队列（Promise、MutationObserver）
3. 执行宏任务队列（setTimeout、setInterval、I/O）
4. 重复以上步骤

---

### 3. var、let、const 的区别

**答案：**

| 特性 | var | let | const |
|------|-----|-----|-------|
| 作用域 | 函数作用域 | 块级作用域 | 块级作用域 |
| 变量提升 | 是 | 否（暂时性死区）| 否（暂时性死区）|
| 重复声明 | 允许 | 不允许 | 不允许 |
| 重新赋值 | 允许 | 允许 | 不允许 |

```javascript
// var 的变量提升
console.log(a); // undefined
var a = 1;

// let 的暂时性死区
console.log(b); // ReferenceError
let b = 2;

// const 必须初始化
const c; // SyntaxError
```

---

### 4. 解释 this 的指向问题

**答案：**
this 的指向取决于函数的调用方式：

```javascript
// 1. 默认绑定（独立函数调用）
function foo() {
    console.log(this); // window（严格模式下为 undefined）
}
foo();

// 2. 隐式绑定（作为对象方法调用）
const obj = {
    name: 'Tom',
    sayName() {
        console.log(this.name); // 'Tom'
    }
};
obj.sayName();

// 3. 显式绑定（call、apply、bind）
function greet(greeting) {
    console.log(`${greeting}, ${this.name}`);
}
greet.call({ name: 'Alice' }, 'Hello'); // 'Hello, Alice'

// 4. new 绑定
function Person(name) {
    this.name = name;
}
const person = new Person('Bob');
console.log(person.name); // 'Bob'

// 5. 箭头函数（继承外层作用域的 this）
const obj2 = {
    name: 'Tom',
    sayName: () => {
        console.log(this.name); // undefined（指向外层）
    }
};
```

---

### 5. 原型和原型链

**答案：**

```javascript
// 每个函数都有 prototype 属性
function Person(name) {
    this.name = name;
}

Person.prototype.sayHello = function() {
    console.log(`Hello, I'm ${this.name}`);
};

const person = new Person('Tom');

// 原型链查找
console.log(person.__proto__ === Person.prototype); // true
console.log(Person.prototype.__proto__ === Object.prototype); // true
console.log(Object.prototype.__proto__); // null
```

**原型链示意图：**
```
person → Person.prototype → Object.prototype → null
```

---

### 6. Promise 的使用和实现

**答案：**

```javascript
// Promise 的基本使用
const promise = new Promise((resolve, reject) => {
    setTimeout(() => {
        resolve('success');
    }, 1000);
});

promise
    .then(result => console.log(result))
    .catch(error => console.log(error))
    .finally(() => console.log('完成'));

// Promise.all - 所有都成功才成功
Promise.all([promise1, promise2, promise3])
    .then(results => console.log(results));

// Promise.race - 返回最先完成的
Promise.race([promise1, promise2])
    .then(result => console.log(result));

// Promise.allSettled - 等待所有完成（无论成功失败）
Promise.allSettled([promise1, promise2])
    .then(results => console.log(results));
```

---

### 7. async/await 的使用

**答案：**

```javascript
// async/await 是 Promise 的语法糖
async function fetchData() {
    try {
        const response = await fetch('/api/data');
        const data = await response.json();
        return data;
    } catch (error) {
        console.error('请求失败:', error);
    }
}

// 并行执行多个异步操作
async function fetchAllData() {
    const [users, posts] = await Promise.all([
        fetch('/api/users').then(r => r.json()),
        fetch('/api/posts').then(r => r.json())
    ]);
    return { users, posts };
}
```

---

## CSS 相关

### 1. CSS 盒模型

**答案：**
CSS 盒模型包括：content、padding、border、margin

```css
/* 标准盒模型（content-box）*/
/* width = 内容宽度 */
.standard-box {
    box-sizing: content-box;
    width: 200px;
    padding: 20px;
    border: 5px solid black;
    /* 实际宽度 = 200 + 20*2 + 5*2 = 250px */
}

/* IE 盒模型（border-box）*/
/* width = 内容 + padding + border */
.ie-box {
    box-sizing: border-box;
    width: 200px;
    padding: 20px;
    border: 5px solid black;
    /* 实际宽度 = 200px */
}
```

---

### 2. Flexbox 布局

**答案：**

```css
/* Flex 容器 */
.container {
    display: flex;
    flex-direction: row; /* 主轴方向 */
    justify-content: center; /* 主轴对齐 */
    align-items: center; /* 交叉轴对齐 */
    flex-wrap: wrap; /* 换行 */
    gap: 10px; /* 间距 */
}

/* Flex 子项 */
.item {
    flex: 1; /* flex-grow: 1, flex-shrink: 1, flex-basis: 0% */
    order: 1; /* 排序 */
    align-self: flex-start; /* 单独对齐 */
}
```

---

### 3. CSS 实现元素居中的方式

**答案：**

```css
/* 1. Flexbox 居中 */
.parent {
    display: flex;
    justify-content: center;
    align-items: center;
}

/* 2. Grid 居中 */
.parent {
    display: grid;
    place-items: center;
}

/* 3. 绝对定位 + transform */
.parent {
    position: relative;
}
.child {
    position: absolute;
    top: 50%;
    left: 50%;
    transform: translate(-50%, -50%);
}

/* 4. 绝对定位 + margin: auto */
.parent {
    position: relative;
}
.child {
    position: absolute;
    top: 0;
    left: 0;
    right: 0;
    bottom: 0;
    margin: auto;
    width: 100px;
    height: 100px;
}

/* 5. 行内元素居中 */
.parent {
    text-align: center; /* 水平居中 */
    line-height: 100px; /* 垂直居中（单行文本）*/
}
```

---

### 4. BFC（块级格式化上下文）

**答案：**
BFC 是一个独立的渲染区域，内部元素的布局不会影响外部。

**触发 BFC 的条件：**
- `float` 不为 `none`
- `position` 为 `absolute` 或 `fixed`
- `display` 为 `inline-block`、`flex`、`grid`、`table-cell` 等
- `overflow` 不为 `visible`

```css
/* 清除浮动 */
.clearfix {
    overflow: hidden; /* 触发 BFC */
}

/* 防止 margin 重叠 */
.parent {
    overflow: hidden;
}
```

---

### 5. CSS 选择器优先级

**答案：**

优先级从高到低：
1. `!important`
2. 行内样式 (1000)
3. ID 选择器 (100)
4. 类选择器、属性选择器、伪类 (10)
5. 元素选择器、伪元素 (1)
6. 通配符、继承 (0)

```css
/* 优先级计算示例 */
#header .nav li a { } /* 100 + 10 + 1 + 1 = 112 */
.nav .item a.active { } /* 10 + 10 + 1 + 10 = 31 */
```

---

## HTML 相关

### 1. HTML5 新特性

**答案：**
- 语义化标签：`<header>`, `<nav>`, `<section>`, `<article>`, `<footer>`
- 表单增强：`<input type="email/date/range/color">`
- 多媒体：`<video>`, `<audio>`
- Canvas 和 SVG
- Web Storage：localStorage、sessionStorage
- Web Workers
- WebSocket
- 地理定位 API

---

### 2. 语义化 HTML 的意义

**答案：**
- 提高代码可读性和可维护性
- 有利于 SEO 优化
- 便于屏幕阅读器等辅助设备解析
- 在 CSS 加载失败时也能呈现清晰的结构

```html
<!-- 不语义化 -->
<div class="header">
    <div class="nav">...</div>
</div>

<!-- 语义化 -->
<header>
    <nav>...</nav>
</header>
```

---

## React 框架

### 1. React 组件的生命周期

**答案：**

**类组件生命周期：**
```javascript
class MyComponent extends React.Component {
    // 挂载阶段
    constructor(props) { }
    static getDerivedStateFromProps(props, state) { }
    render() { }
    componentDidMount() { }

    // 更新阶段
    shouldComponentUpdate(nextProps, nextState) { }
    getSnapshotBeforeUpdate(prevProps, prevState) { }
    componentDidUpdate(prevProps, prevState, snapshot) { }

    // 卸载阶段
    componentWillUnmount() { }
}
```

**函数组件（Hooks）：**
```javascript
function MyComponent() {
    // 相当于 componentDidMount 和 componentDidUpdate
    useEffect(() => {
        // 副作用逻辑
        return () => {
            // 清理函数，相当于 componentWillUnmount
        };
    }, [dependencies]);
}
```

---

### 2. React Hooks 详解

**答案：**

```javascript
import { useState, useEffect, useContext, useRef, useMemo, useCallback } from 'react';

function MyComponent() {
    // 1. useState - 状态管理
    const [count, setCount] = useState(0);

    // 2. useEffect - 副作用处理
    useEffect(() => {
        document.title = `Count: ${count}`;
    }, [count]);

    // 3. useRef - 保存可变值或 DOM 引用
    const inputRef = useRef(null);

    // 4. useMemo - 缓存计算结果
    const expensiveValue = useMemo(() => {
        return computeExpensiveValue(count);
    }, [count]);

    // 5. useCallback - 缓存函数
    const handleClick = useCallback(() => {
        setCount(c => c + 1);
    }, []);

    // 6. useContext - 使用上下文
    const theme = useContext(ThemeContext);

    return (
        <div>
            <input ref={inputRef} />
            <button onClick={handleClick}>{count}</button>
        </div>
    );
}
```

---

### 3. React 的虚拟 DOM 和 Diff 算法

**答案：**
- 虚拟 DOM 是真实 DOM 的 JavaScript 对象表示
- 当状态改变时，React 会创建新的虚拟 DOM 树
- 通过 Diff 算法比较新旧虚拟 DOM，找出最小变更
- 批量更新真实 DOM

**Diff 策略：**
1. 同层比较，不跨层级
2. 不同类型的元素会产生不同的树
3. 通过 key 标识哪些子元素是稳定的

```jsx
// key 的正确使用
{items.map(item => (
    <ListItem key={item.id} data={item} />
))}
```

---

### 4. React 状态管理方案

**答案：**

```javascript
// 1. Context API
const ThemeContext = React.createContext('light');

function App() {
    return (
        <ThemeContext.Provider value="dark">
            <ThemedButton />
        </ThemeContext.Provider>
    );
}

// 2. Redux
import { createStore } from 'redux';

const reducer = (state = { count: 0 }, action) => {
    switch (action.type) {
        case 'INCREMENT':
            return { count: state.count + 1 };
        default:
            return state;
    }
};

const store = createStore(reducer);

// 3. Zustand（轻量级状态管理）
import create from 'zustand';

const useStore = create(set => ({
    count: 0,
    increment: () => set(state => ({ count: state.count + 1 }))
}));
```

---

## Vue 框架

### 1. Vue 的响应式原理

**答案：**

**Vue 2（Object.defineProperty）：**
```javascript
function defineReactive(obj, key, val) {
    Object.defineProperty(obj, key, {
        get() {
            // 依赖收集
            return val;
        },
        set(newVal) {
            if (val !== newVal) {
                val = newVal;
                // 派发更新
            }
        }
    });
}
```

**Vue 3（Proxy）：**
```javascript
const reactive = (target) => {
    return new Proxy(target, {
        get(target, key, receiver) {
            // 依赖收集
            track(target, key);
            return Reflect.get(target, key, receiver);
        },
        set(target, key, value, receiver) {
            const result = Reflect.set(target, key, value, receiver);
            // 派发更新
            trigger(target, key);
            return result;
        }
    });
};
```

---

### 2. Vue 组件通信方式

**答案：**

```javascript
// 1. Props / Emit
// 父组件
<Child :message="msg" @update="handleUpdate" />

// 子组件
props: ['message'],
methods: {
    sendToParent() {
        this.$emit('update', data);
    }
}

// 2. Provide / Inject
// 祖先组件
provide() {
    return { theme: this.theme };
}

// 后代组件
inject: ['theme']

// 3. Vuex / Pinia
import { defineStore } from 'pinia';

export const useCounterStore = defineStore('counter', {
    state: () => ({ count: 0 }),
    actions: {
        increment() {
            this.count++;
        }
    }
});

// 4. Event Bus（Vue 2）
const bus = new Vue();
bus.$emit('event', data);
bus.$on('event', callback);
```

---

### 3. Vue 的 computed 和 watch 的区别

**答案：**

```javascript
export default {
    data() {
        return {
            firstName: 'John',
            lastName: 'Doe',
            searchQuery: ''
        };
    },
    
    // computed - 计算属性，有缓存
    computed: {
        fullName() {
            return `${this.firstName} ${this.lastName}`;
        }
    },
    
    // watch - 侦听器，适合异步操作
    watch: {
        searchQuery(newVal, oldVal) {
            // 防抖搜索
            this.debouncedSearch(newVal);
        }
    }
};
```

| 特性 | computed | watch |
|------|----------|-------|
| 缓存 | 有 | 无 |
| 返回值 | 必须 | 不需要 |
| 异步 | 不支持 | 支持 |
| 使用场景 | 依赖多个数据的计算 | 数据变化后的副作用 |

---

## 网络与性能优化

### 1. HTTP 缓存策略

**答案：**

**强缓存：**
- `Cache-Control: max-age=31536000`
- `Expires: Wed, 21 Oct 2025 07:28:00 GMT`

**协商缓存：**
- `Last-Modified` / `If-Modified-Since`
- `ETag` / `If-None-Match`

```
首次请求 → 服务器返回 200 + 资源 + 缓存标识
↓
再次请求 → 检查强缓存
↓
未过期 → 使用缓存（200 from cache）
过期 → 协商缓存（带上标识请求）
↓
资源未变 → 304 Not Modified
资源改变 → 200 + 新资源
```

---

### 2. 跨域解决方案

**答案：**

```javascript
// 1. CORS（服务端设置）
Access-Control-Allow-Origin: https://example.com
Access-Control-Allow-Methods: GET, POST, PUT
Access-Control-Allow-Headers: Content-Type
Access-Control-Allow-Credentials: true

// 2. 代理服务器（开发环境）
// vite.config.js
export default {
    server: {
        proxy: {
            '/api': {
                target: 'http://api.example.com',
                changeOrigin: true,
                rewrite: path => path.replace(/^\/api/, '')
            }
        }
    }
};

// 3. JSONP（仅支持 GET）
function jsonp(url, callback) {
    const script = document.createElement('script');
    const callbackName = `jsonp_${Date.now()}`;
    window[callbackName] = (data) => {
        callback(data);
        delete window[callbackName];
        document.body.removeChild(script);
    };
    script.src = `${url}?callback=${callbackName}`;
    document.body.appendChild(script);
}
```

---

### 3. 前端性能优化

**答案：**

**加载优化：**
- 代码分割（Code Splitting）
- 懒加载（Lazy Loading）
- 预加载（Preload/Prefetch）
- 资源压缩（Gzip/Brotli）
- CDN 加速

**渲染优化：**
- 减少重排重绘
- 使用 CSS3 硬件加速
- 虚拟列表
- 防抖节流

```javascript
// 防抖
function debounce(fn, delay) {
    let timer = null;
    return function(...args) {
        clearTimeout(timer);
        timer = setTimeout(() => fn.apply(this, args), delay);
    };
}

// 节流
function throttle(fn, delay) {
    let lastTime = 0;
    return function(...args) {
        const now = Date.now();
        if (now - lastTime >= delay) {
            fn.apply(this, args);
            lastTime = now;
        }
    };
}

// 图片懒加载
const observer = new IntersectionObserver((entries) => {
    entries.forEach(entry => {
        if (entry.isIntersecting) {
            const img = entry.target;
            img.src = img.dataset.src;
            observer.unobserve(img);
        }
    });
});

document.querySelectorAll('img[data-src]').forEach(img => {
    observer.observe(img);
});
```

---

## 手写代码题

### 1. 实现深拷贝

```javascript
function deepClone(obj, hash = new WeakMap()) {
    if (obj === null || typeof obj !== 'object') return obj;
    if (obj instanceof Date) return new Date(obj);
    if (obj instanceof RegExp) return new RegExp(obj);
    
    // 处理循环引用
    if (hash.has(obj)) return hash.get(obj);
    
    const clone = Array.isArray(obj) ? [] : {};
    hash.set(obj, clone);
    
    for (const key in obj) {
        if (obj.hasOwnProperty(key)) {
            clone[key] = deepClone(obj[key], hash);
        }
    }
    
    return clone;
}
```

---

### 2. 实现 Promise.all

```javascript
function promiseAll(promises) {
    return new Promise((resolve, reject) => {
        const results = [];
        let completedCount = 0;
        
        promises.forEach((promise, index) => {
            Promise.resolve(promise)
                .then(value => {
                    results[index] = value;
                    completedCount++;
                    if (completedCount === promises.length) {
                        resolve(results);
                    }
                })
                .catch(reject);
        });
    });
}
```

---

### 3. 实现 bind 函数

```javascript
Function.prototype.myBind = function(context, ...args) {
    const fn = this;
    return function(...innerArgs) {
        return fn.apply(
            this instanceof fn ? this : context,
            [...args, ...innerArgs]
        );
    };
};
```

---

### 4. 实现 new 操作符

```javascript
function myNew(Constructor, ...args) {
    // 1. 创建空对象，继承构造函数的原型
    const obj = Object.create(Constructor.prototype);
    // 2. 执行构造函数
    const result = Constructor.apply(obj, args);
    // 3. 返回对象
    return result instanceof Object ? result : obj;
}
```

---

### 5. 实现数组扁平化

```javascript
// 方法1：递归
function flatten(arr) {
    return arr.reduce((acc, cur) => {
        return acc.concat(Array.isArray(cur) ? flatten(cur) : cur);
    }, []);
}

// 方法2：使用 flat
const result = arr.flat(Infinity);

// 方法3：迭代
function flatten(arr) {
    const stack = [...arr];
    const result = [];
    while (stack.length) {
        const item = stack.pop();
        if (Array.isArray(item)) {
            stack.push(...item);
        } else {
            result.unshift(item);
        }
    }
    return result;
}
```

---

### 6. 实现发布订阅模式

```javascript
class EventEmitter {
    constructor() {
        this.events = {};
    }
    
    on(event, callback) {
        if (!this.events[event]) {
            this.events[event] = [];
        }
        this.events[event].push(callback);
        return this;
    }
    
    off(event, callback) {
        if (this.events[event]) {
            this.events[event] = this.events[event].filter(cb => cb !== callback);
        }
        return this;
    }
    
    emit(event, ...args) {
        if (this.events[event]) {
            this.events[event].forEach(callback => {
                callback.apply(this, args);
            });
        }
        return this;
    }
    
    once(event, callback) {
        const wrapper = (...args) => {
            callback.apply(this, args);
            this.off(event, wrapper);
        };
        this.on(event, wrapper);
        return this;
    }
}
```

---

### 7. 实现 LRU 缓存

```javascript
class LRUCache {
    constructor(capacity) {
        this.capacity = capacity;
        this.cache = new Map();
    }
    
    get(key) {
        if (!this.cache.has(key)) return -1;
        const value = this.cache.get(key);
        // 移到末尾（最近使用）
        this.cache.delete(key);
        this.cache.set(key, value);
        return value;
    }
    
    put(key, value) {
        if (this.cache.has(key)) {
            this.cache.delete(key);
        } else if (this.cache.size >= this.capacity) {
            // 删除最久未使用的（第一个）
            const firstKey = this.cache.keys().next().value;
            this.cache.delete(firstKey);
        }
        this.cache.set(key, value);
    }
}
```

---

## 总结

前端面试的核心知识点：

1. **JavaScript 基础**：闭包、原型链、this、异步编程
2. **CSS 布局**：Flexbox、Grid、盒模型、BFC
3. **框架原理**：React/Vue 的核心概念和实现原理
4. **性能优化**：加载优化、渲染优化、缓存策略
5. **手写代码**：常见的工具函数和设计模式

祝面试顺利！🎉
