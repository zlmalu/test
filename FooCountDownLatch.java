import java.util.concurrent.CountDownLatch;

/**
 * LeetCode 1114 - 按序打印
 * 使用 CountDownLatch（倒计时门闩）实现
 * 
 * CountDownLatch 是一种一次性的同步工具：
 * - countDown() 计数器减1
 * - await() 阻塞等待计数器归零
 * 注意：CountDownLatch 不可重用
 */
class FooCountDownLatch {
    
    private final CountDownLatch latch1 = new CountDownLatch(1);
    private final CountDownLatch latch2 = new CountDownLatch(1);

    public FooCountDownLatch() {
        // 初始化
    }

    public void first(Runnable printFirst) throws InterruptedException {
        printFirst.run();
        // 计数器减1，唤醒等待的 second
        latch1.countDown();
    }

    public void second(Runnable printSecond) throws InterruptedException {
        // 等待 latch1 归零
        latch1.await();
        printSecond.run();
        // 计数器减1，唤醒等待的 third
        latch2.countDown();
    }

    public void third(Runnable printThird) throws InterruptedException {
        // 等待 latch2 归零
        latch2.await();
        printThird.run();
    }

    // 测试代码
    public static void main(String[] args) throws InterruptedException {
        FooCountDownLatch foo = new FooCountDownLatch();
        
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
