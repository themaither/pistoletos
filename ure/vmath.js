const vmath = {
    __proto__: null,

    /**
     * rectangles are objects with width, height, x and y.
    **/
    rects: {
        __proto__: null,

        /**
         * check if two rectangles collide
        **/
        collides: (lhs, rhs) => {
            const lhs_begin_x = lhs.x - lhs.width / 2;
            const lhs_end_x = lhs.x + lhs.width / 2;
            const lhs_begin_y = lhs.y - lhs.height / 2;
            const lhs_end_y = lhs.y + lhs.height / 2;

            const rhs_begin_x = rhs.x - rhs.width / 2;
            const rhs_end_x = rhs.x + rhs.width / 2;
            const rhs_begin_y = rhs.y - rhs.height / 2;
            const rhs_end_y = rhs.y + rhs.height / 2;

            return lhs_end_x > rhs_begin_x && lhs_begin_x < rhs_end_x &&
                   lhs_end_y > rhs_begin_y && lhs_begin_y < rhs_end_y;
        },

        /**
         * check point is inside rect
        **/
        inside: (point, rect) => {
            const rect_begin_x = rect.x - rect.width / 2;
            const rect_end_x = rect.x + rect.width / 2;
            const rect_begin_y = rect.y - rect.height / 2;
            const rect_end_y = rect.y + rect.height / 2;

            return point.x > rect_begin_x && point.x < rect_end_x &&
                   point.y > rect_begin_y && point.y < rect_end_y;
        },

        max: (rect, bounds) => {
            return {
                x: rect.x,
                y: rect.y,
                width: Math.max(rect.width, bounds.width),
                height: Math.max(rect.height, bounds.height)
            };
        },

        /**
         * applies dx and dy
        **/
        applyD: (r) => {
            const clone = structuredClone(r);
            clone.x = r.x + r.dx;
            clone.y = r.y + r.dy;
            clone.dx = 0;
            clone.dy = 0;

            return clone;
        },

        /**
         * applies dx
         **/
        applyDX: (r) => {
            const clone = structuredClone(r);
            clone.x = r.x + r.dx;
            clone.dx = 0;

            return clone;
        },

        /**
         * applies dY
         **/
        applyDY: (r) => {
            const clone = structuredClone(r);
            clone.y = r.y + r.dy;
            clone.dy = 0;

            return clone;
        }
    },

    /**
     * wranges are objects with begin and width, essentially a 1D rectangle
     **/
    wranges: {
        collides: (lhs, rhs) => {
            const lhs_begin = lhs.begin - lhs.width / 2;
            const lhs_end = lhs.begin + lhs.width / 2;
            const rhs_begin = rhs.begin - rhs.width / 2;
            const rhs_end = rhs.begin + rhs.width / 2;
            return lhs_end > rhs_begin && lhs_begin < rhs_end;
        },

        fromX: (rect) => {
            return { begin: rect.x, width: rect.width };
        },

        fromY: (rect) => {
            return { begin: rect.y, height: rect.height };
        }
    },
}
