/**
 * LeetCode 1114 - 按序打印
 * 使用 volatile 关键字实现（无锁方案）
 * 
 * volatile 保证了变量的可见性：
 * - 一个线程修改了 volatile 变量的值，其他线程能立即看到
 * - 禁止指令重排序
 * 
 * 注意：这种方案使用自旋等待，CPU占用较高，不推荐在生产环境使用
 */
class FooVolatile {
    
    private volatile int flag = 1;

    public FooVolatile() {
        // 初始化
    }

    public void first(Runnable printFirst) throws InterruptedException {
        printFirst.run();
        flag = 2;
    }

    public void second(Runnable printSecond) throws InterruptedException {
        // 自旋等待
        while (flag != 2) {
            Thread.yield();  // 让出CPU时间片，减少CPU占用
        }
        printSecond.run();
        flag = 3;
    }

    public void third(Runnable printThird) throws InterruptedException {
        // 自旋等待
        while (flag != 3) {
            Thread.yield();
        }
        printThird.run();
    }

    // 测试代码
    public static void main(String[] args) throws InterruptedException {
        FooVolatile foo = new FooVolatile();
        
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
