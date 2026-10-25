/**
 * simple runtime for screens which attaches screen to an elements and runs draw
 * and update on it.
 *
 * --- USAGE ---
 *
 *  screenRuntime.start(SCREEN, [ELEMENT]);
 *
**/
const screenRuntime = {
    __proto__: null,

    /**
     * attaches screen to an element (or a body if no element is passed)
     * and start updating it
    **/
    start(screen, element) {
        if (typeof element === 'undefined')
        {
            element = document.querySelector('body');
        }

        function loop(timeMS)
        {
            const time = timeMS / 1000;
            const deltaTime = time - previousTime;

            screen.update(deltaTime);

            if (screen.done)
            {
                screen.detach();
                return;
            }

            previousTime = time;
            requestAnimationFrame(loop);
        }

        screen.attach({element: element});

        let previousTime = performance.now() / 1000;
        loop(performance.now());
    }
}
