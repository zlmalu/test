/**
 * LeetCode 1114 - 按序打印
 * 使用 synchronized + wait/notify 实现
 * 
 * 这是Java最基本的同步机制：
 * - synchronized 获取对象的内置锁
 * - wait() 释放锁并等待
 * - notify()/notifyAll() 唤醒等待的线程
 */
class FooSynchronized {
    
    private final Object lock = new Object();
    private int flag = 1;

    public FooSynchronized() {
        // 初始化
    }

    public void first(Runnable printFirst) throws InterruptedException {
        synchronized (lock) {
            printFirst.run();
            flag = 2;
            lock.notifyAll();  // 唤醒所有等待的线程
        }
    }

    public void second(Runnable printSecond) throws InterruptedException {
        synchronized (lock) {
            while (flag != 2) {
                lock.wait();  // 等待 first 完成
            }
            printSecond.run();
            flag = 3;
            lock.notifyAll();
        }
    }

    public void third(Runnable printThird) throws InterruptedException {
        synchronized (lock) {
            while (flag != 3) {
                lock.wait();  // 等待 second 完成
            }
            printThird.run();
        }
    }

    // 测试代码
    public static void main(String[] args) throws InterruptedException {
        FooSynchronized foo = new FooSynchronized();
        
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
        
        // 故意乱序启动线程
        t3.start();
        t2.start();
        t1.start();
        
        t1.join();
        t2.join();
        t3.join();
    }
}
