import java.util.concurrent.Semaphore;

/**
 * LeetCode 1114 - 按序打印
 * 使用 Semaphore（信号量）实现
 * 
 * Semaphore 是一种基于计数的同步机制：
 * - acquire() 获取许可，如果没有可用许可则阻塞
 * - release() 释放许可
 */
class FooSemaphore {
    
    // 初始许可数为0，second和third需要等待
    private final Semaphore sem1 = new Semaphore(0);
    private final Semaphore sem2 = new Semaphore(0);

    public FooSemaphore() {
        // 初始化
    }

    public void first(Runnable printFirst) throws InterruptedException {
        // first 直接执行
        printFirst.run();
        // 释放信号量，允许 second 执行
        sem1.release();
    }

    public void second(Runnable printSecond) throws InterruptedException {
        // 等待 first 完成（等待 sem1 可用）
        sem1.acquire();
        printSecond.run();
        // 释放信号量，允许 third 执行
        sem2.release();
    }

    public void third(Runnable printThird) throws InterruptedException {
        // 等待 second 完成（等待 sem2 可用）
        sem2.acquire();
        printThird.run();
    }

    // 测试代码
    public static void main(String[] args) throws InterruptedException {
        FooSemaphore foo = new FooSemaphore();
        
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
