#include <linux/device.h>
#include <linux/err.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/pr.h>
#include <linux/posix-clock.h>

/* Module structure */
struct posix_mars_clock {
    struct posix_clock clock;
    struct device dev;
};

/* Mars clock ops */
static int mars_clk_gettime(struct posix_clock *pc, struct timespec64 *ts)
{
    *ts = ns_to_timespec64(0);

    // for now, 0 - later this will be the time conversion (if I'm understanding this right)
    return 0;
}

static int mars_clk_release(struct posix_clock_context *pccontext)
{
    // TODO: nothing to do?
    return 0;
}

static struct posix_clock_operations mars_clk_ops = {
    .owner = THIS_MODULE,
    .clock_gettime = mars_clk_gettime,
    .release = mars_clk_release,
};

static void mars_clk_device_release(struct device *dev)
{
    struct posix_mars_clock *mars_clk = container_of(dev, struct posix_mars_clock, dev);

    kfree(mars_clk);
}


static int __init posix_mars_clock_init(void)
{
    struct posix_mars_clock *mars_clk;
    int err = 0;

    mars_clk = kzalloc_obj(struct posix_mars_clock);
    if(!mars_clk) {
        return -ENOMEM;
    }

    mars_clk->clock.ops = mars_clk_ops;

    device_initialize(&mars_clk->dev);
    mars_clk->dev.release = mars_clk_device_release;
    dev_set_drvdata(&mars_clk->dev, mars_clk);
    dev_set_name(&mars_clk->dev, "mars");

    // (deep breath)
    err = posix_clock_register(&mars_clk->clock, &mars_clk->dev);
    if(err) {
        pr_err("Couldn't create clock\n");
        put_device(&mars_clk->dev);
        return err;
    }

    return 0;
}
module_init(posix_mars_clock_init);

static void __exit posix_mars_clock_exit(void)
{
    // TODO: Unregister clocks
}

module_exit(posix_mars_clock_exit);

MODULE_DESCRIPTION("Mars clock attempt");
MODULE_LICENSE("GPL");
