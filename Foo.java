import java.util.concurrent.locks.Lock;
import java.util.concurrent.locks.ReentrantLock;
import java.util.concurrent.locks.Condition;

/**
 * LeetCode 1114 - 按序打印
 * 使用 ReentrantLock + Condition 实现
 * 
 * 三个不同的线程会共用一个 Foo 实例：
 * - 线程 A 调用 first() 方法
 * - 线程 B 调用 second() 方法
 * - 线程 C 调用 third() 方法
 * 
 * 要求：无论启动顺序如何，都要保证按序输出 "first" -> "second" -> "third"
 */
class Foo {
    
    private final Lock lock = new ReentrantLock();
    private final Condition condition1 = lock.newCondition();
    private final Condition condition2 = lock.newCondition();
    
    // 控制执行顺序的标志
    private int flag = 1;  // 1=first可执行, 2=second可执行, 3=third可执行

    public Foo() {
        // 初始化
    }

    public void first(Runnable printFirst) throws InterruptedException {
        lock.lock();
        try {
            // first 方法直接执行，无需等待
            printFirst.run();
            // 设置标志，允许 second 执行
            flag = 2;
            // 唤醒等待 condition1 的线程
            condition1.signal();
        } finally {
            lock.unlock();
        }
    }

    public void second(Runnable printSecond) throws InterruptedException {
        lock.lock();
        try {
            // 等待 first 完成
            while (flag != 2) {
                condition1.await();
            }
            printSecond.run();
            // 设置标志，允许 third 执行
            flag = 3;
            // 唤醒等待 condition2 的线程
            condition2.signal();
        } finally {
            lock.unlock();
        }
    }

    public void third(Runnable printThird) throws InterruptedException {
        lock.lock();
        try {
            // 等待 second 完成
            while (flag != 3) {
                condition2.await();
            }
            printThird.run();
        } finally {
            lock.unlock();
        }
    }

    // 测试代码
    public static void main(String[] args) throws InterruptedException {
        Foo foo = new Foo();
        
        Thread t1 = new Thread(() -> {
            try {
                foo.first(() -> System.out.print("first"));
            } catch (InterruptedException e) {
                e.printStackTrace();
            }
        });
        
        Thread t2 = new Thread(() -> {
            try {
                foo.second(() -> System.out.print("second"));
            } catch (InterruptedException e) {
                e.printStackTrace();
            }
        });
        
        Thread t3 = new Thread(() -> {
            try {
                foo.third(() -> System.out.println("third"));
            } catch (InterruptedException e) {
                e.printStackTrace();
            }
        });
        
        // 故意乱序启动线程，验证按序输出
        t3.start();
        t2.start();
        t1.start();
        
        t1.join();
        t2.join();
        t3.join();
    }
}
