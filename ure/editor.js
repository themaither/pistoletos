/* namespace stub */
if (typeof screens === 'undefined')
    screens = { __proto__: null };

screens.Editor = (args) => {
    let self = {};

    let ctx;

    let symbols = {
        hidden: Symbol('screens.Editor.#symbols.hidden')
    };

    self.objects = [];

    self.selection = null;

    self.defaultPrefab = {
        color: 'red',
        tag: '',
        data: '',
        width: 20,
        height: 20,
    };

    self.prefabs = {};

    self.selectedPrefab = self.defaultPrefab;

    self.offsetX = 0;
    self.offsetY = 0;

    self.done = false;

    self.moveSelMouseDrag = false;
    self.moveScrMouseDrag = false;

/* MARK2 */
    function export_dlf()
    {
        let result = "";
        console.log(self.objects);
        for (const object of self.objects)
        {
            result += `x ${object.x}\n`;
            result += `y ${object.y}\n`;
            result += `width ${object.width}\n`;
            result += `height ${object.height}\n`;
            if (object.tag !== "")
                result += `tag ${object.tag}\n`;
            if (object.data !== "")
                result += `data ${object.data}\n`;
            result += "mkrectangle\n";
            console.log(object);
        }
        return result;
    }

    function showProperties(obj)
    {
        self.properties.innerHTML = ``;

        if (obj === null)
        {
            return;
        }

        function addField(name, type, what)
        {
            const label = document.createElement('label');
            label.style.gridColumn = 1;
            label.innerText = name;

            const input = document.createElement('input');
            input.style.gridColumn = 2;
            input.type = type;
            if (type === 'number')
            {
                input.valueAsNumber = obj[what];
                input.addEventListener('input', (e) => {
                    obj[what] = input.valueAsNumber;
                });
            }
            else
            {
                input.value = obj[what];
                input.addEventListener('input', (e) => {
                    obj[what] = input.value;
                });
            }
            self.properties.appendChild(label);
            self.properties.appendChild(input);
        }

        addField('x', 'number', 'x');
        addField('y', 'number', 'y');
        addField('width', 'number', 'width');
        addField('height', 'number', 'height');
        addField('color', 'text', 'color');
        addField('tag', 'text', 'tag');

        {
            const label = document.createElement('label');
            label.style.gridColumnStart = 1;
            label.style.gridColumnEnd = -1;
            label.innerText = 'data';

            const input = document.createElement('textarea');
            input.style.gridColumnStart = 1;
            input.style.gridColumnEnd = -1;
            input.style.height = "800%";
            input.value = obj.data;
            input.style.resize = 'vertical';
            input.addEventListener('input', (e) => {
                obj.data = input.value;
            });

            self.properties.appendChild(label);
            self.properties.appendChild(input);
        }

    }

    function alignCursor(p)
    {
        const newPos = {x: p.x, y: p.y};

        /* alignment to X axis */
        if (self.switchAlignX.checked)
            if (p.y > (0 + self.offsetY) - 8 && p.y < (0 + self.offsetY) + 8)
            {
                newPos.y = 0 + self.offsetY;
            }

        /* alignment to Y axis */
        if (self.switchAlignY.checked)
            if (p.x > (0 + self.offsetX) - 8 && p.x < (0 + self.offsetX) + 8)
            {
                newPos.x = 0 + self.offsetX;
            }

        if (self.switchAlignScreen.checked)
        {
            if (p.y > (0 + self.offsetY) - 8 && p.y < (400 + self.offsetY) + 8)
                if (p.x > (0 + self.offsetX) - 8 && p.x < (0 + self.offsetX) + 8)
                {
                    newPos.x = 0 + self.offsetX;
                }

            if (p.y > (0 + self.offsetY) - 8 && p.y < (400 + self.offsetY) + 8)
                if (p.x > (640 + self.offsetX) - 8 && p.x < (640 + self.offsetX) + 8)
                {
                    newPos.x = 640 + self.offsetX;
                }

            if (p.x > (0 + self.offsetX) - 8 && p.x < (640 + self.offsetX) + 8)
                if (p.y > (0 + self.offsetY) - 8 && p.y < (0 + self.offsetY) + 8)
                {
                    newPos.y = 0 + self.offsetY;
                }

            if (p.x > (0 + self.offsetX) - 8 && p.x < (640 + self.offsetX) + 8)
                if (p.y > (400 + self.offsetY) - 8 && p.y < (400 + self.offsetY) + 8)
                {
                    newPos.y = 400 + self.offsetY;
                }
        }

        if (self.switchAlignGrid.checked)
        {
            const d = ctx.element.querySelector('#grid-density').valueAsNumber;
            newPos.x = (d * Math.round((newPos.x - self.offsetX) / d)) + self.offsetX;
            newPos.y = (d * Math.round((newPos.y - self.offsetY) / d)) + self.offsetY;
        }

        return newPos;
    }

    self.attach = (inctx) => {
        ctx = inctx;

        /* storing previous children of ctx.element to be retreived when */
        /* detaching */
        self.previousChildren = [];
        for (const child of ctx.element.children)
        {
            self.previousChildren.push(child);
        }

        self.keydown = (e) => {
            // ignore event if editing text
            if (e.target.namespaceURI === 'http://www.w3.org/1999/xhtml'
                && e.target.nodeName.toLowerCase() === "input"
                && e.target.type === 'text' || e.target.type === 'number')
            {
                return;
            }

            // same for textarea
            if (e.target.namespaceURI === 'http://www.w3.org/1999/xhtml'
                && e.target.nodeName.toLowerCase() === "textarea")
            {
                return;
            }

            if (e.key === 'Delete')
            {
                if (self.selection === null)
                    return;

                for (let i = 0; i < self.objects.length; ++i)
                {
                    if (self.objects[i] === self.selection)
                    {
                        self.objects.splice(i, 1);
                        self.selection = null;
                        self.prefabAddButton.disabled = true;
                        showProperties(self.selection);
                        return;
                    }
                }

                return;
            }

            if (e.key === '1')
            {
                ctx.element.querySelector('#mode-select').checked = true;
            }

            if (e.key === '2')
            {
                ctx.element.querySelector('#mode-add-rect').checked = true;
            }

            if (e.key === '3')
            {
                ctx.element.querySelector('#mode-add-rect-2p').checked = true;
            }

            if (e.key === 'g')
            {
                ctx.element.querySelector('#align-grid').checked ^= true;
            }

            if (e.key === 'h')
            {
                self.selection[symbols.hidden] = true;
                self.selection = null;
                self.prefabAddButton.disabled = true;
                showProperties(self.selection);
            }

            if (e.key === 's')
            {
                for (const obj of self.objects)
                {
                   obj[symbols.hidden] = false;
                }
            }

            if (e.key === ']')
            {
                ctx.element.querySelector('#grid-density').valueAsNumber *= 2;
            }

            if (e.key === '[')
            {
                ctx.element.querySelector('#grid-density').valueAsNumber /= 2;
            }
        }

        document.querySelector('body').addEventListener('keydown', self.keydown);

        ctx.element.innerHTML = `
            <div style="display: grid;
                        grid-template-columns: auto 1fr auto;
                        grid-template-rows: auto 1fr;
                        background-color: gray;">
                <div style="width: 100%;
                            height: 100%;
                            padding: 0.1rem;
                            grid-column-start: 1;
                            grid-column-end: -1;
                            background-color: #61b5ff;
                            border-bottom-style: groove;
                            border-color: #3f95e1;">
                    <button style="background-color: green;" id="export">Export</button>
                    <button style="background-color: green;" id="export-dlf">Export DLF</button>
                    <button style="background-color: red;" id="import">Import</button>
                    | - |
                    <button style="background-color: green;" class="level-load-ls" data-cell="1">Load LS 1</button>
                    <button style="background-color: green;" class="level-load-ls" data-cell="2">LS 2</button>
                    <button style="background-color: green;" class="level-load-ls" data-cell="3">LS 3</button>
                    <button style="background-color: green;" class="level-load-ls" data-cell="4">LS 4</button>
                    <button style="background-color: green;" class="level-load-ls" data-cell="5">LS 5</button>
                    <button style="background-color: green;" class="level-load-ls" data-cell="6">LS 6</button>
                    <button style="background-color: green;" class="level-load-ls" data-cell="7">LS 7</button>
                    <button style="background-color: green;" class="level-load-ls" data-cell="8">LS 8</button>
                    |
                    <button style="background-color: red;" class="level-save-ls" data-cell="1">Save LS 1</button>
                    <button style="background-color: red;" class="level-save-ls" data-cell="2">LS 2</button>
                    <button style="background-color: red;" class="level-save-ls" data-cell="3">LS 3</button>
                    <button style="background-color: red;" class="level-save-ls" data-cell="4">LS 4</button>
                    <button style="background-color: red;" class="level-save-ls" data-cell="5">LS 5</button>
                    <button style="background-color: red;" class="level-save-ls" data-cell="6">LS 6</button>
                    <button style="background-color: red;" class="level-save-ls" data-cell="7">LS 7</button>
                    <button style="background-color: red;" class="level-save-ls" data-cell="8">LS 8</button>
                    | - |
                    <button style="background-color: red;" id="exit">Exit</button>
                </div>
                <div style="width: 100%;
                            height: 100%;
                            padding: 0.1rem;
                            grid-row: 2;
                            background-color: #88f;
                            border-right-style: groove;
                            border-color: #a4a4cb;">
                    <div>
                        --- Mode ---
                        <div>
                            <input checked id="mode-select" type="radio" name="input"></input><label for="mode-select">Select</label>
                        </div>
                        <div>
                            <input id="mode-add-rect" type="radio" name="input"></input><label for="mode-add-rect">Add Rectangle (prefab size)</label>
                        </div>
                        <div>
                            <input id="mode-add-rect-2p" type="radio" name="input"></input><label for="mode-add-rect-2p">Add Rectangle (2 points)</label>
                        </div>
                    </div>
                    <div>
                        --- Options ---
                        <div>
                            <input id="align-x" type="checkbox"></input><label for="align-x">Align X</label>
                        </div>
                        <div>
                            <input id="align-y" type="checkbox"></input><label for="align-y">Align Y</label>
                        </div>
                        <div>
                            <input id="align-screen" type="checkbox"></input><label for="align-screen">Align 640x400 Screen</label>
                        </div>
                        <div>
                            <input id="align-grid" type="checkbox"></input><label for="align-grid">Align grid</label>
                        </div>
                        <div>
                            Grid density
                            <input id="grid-density" type="number" value="10"></input>
                        </div>
                    </div>
                    <div>
                        <button id="prefab-ls-save" style="background-color: red;">LS Save</button>
                        --- Prefabs ---
                        <button id="prefab-ls-load" style="background-color: green;">LS Load</button>
                        <div id="prefabs">
                            <div>
                                <input checked id="prefab-default" type="radio" name="prefab"></input><label for="prefab-default">&ltdefault&gt</label>
                            </div>
                            <div>
                                <input id="prefab-clone" type="radio" name="prefab"></input><label for="prefab-clone">&ltselection&gt</label>
                            </div>
                        </div>
                        <input id="prefab-add-name"></input>
                        <button id="prefab-add" disabled>Add</button>
                    </div>
                </div>
                <div id="canvas-cont" style="grid-column: 2; width: 100%; height: 100%; grid-row: 2;">
                    <canvas></canvas>
                </div>
                <div style="width: 100%;
                            min-width: 15rem;
                            height: 100%;
                            padding: 0.1rem;
                            box-sizing: border-box;
                            grid-row: 2;
                            background-color: #6ac06a;
                            border-left-style: groove;
                            border-color: #5eee5e;">
                    <div style="display: grid;
                                grid-template-columns: auto 1fr;
                                height: auto;
                                row-gap: 0.2rem;
                                column-gap: 1rem;" id="props">
                    </div>
                </div>
                <div id="export-diag" style="display: none;
                                             align-items: center;
                                             justify-content: center;
                                             grid-row: 2;
                                             grid-column: 2;">
                    <div style="background-color: green; padding: 0.5rem;">
                        <textarea id="export-diag-text" style="width: 100%" readonly></textarea>
                        <p>
                            Copy this JSON document to whatever game you have.
                        </p>
                        <button id="export-diag-close">Close</button>
                    </div>
                </div>
                <div id="import-diag" style="display: none;
                                             align-items: center;
                                             justify-content: center;
                                             grid-row: 2;
                                             grid-column: 2;">
                    <div style="background-color: purple; padding: 0.5rem;">
                        <textarea id="import-diag-text" style="width: 100%"></textarea>
                        <p>
                            Put some JSON you got from exporting.
                            <br>
                            I'm to lazy to check so please make input valid for
                            sake of us two.
                        </p>
                        <button id="import-diag-cancel">Cancel</button>
                        <button id="import-diag-confirm">Import!</button>
                    </div>
                </div>
            </div>
        `;

        self.canvas = ctx.element.querySelector('canvas');
        self.canvasContainer = ctx.element.querySelector('#canvas-cont');
        self.modeSelectRadio = ctx.element.querySelector('#mode-select');
        self.modeAddRectRadio = ctx.element.querySelector('#mode-add-rect');
        self.modeAddRect2PRadio = ctx.element.querySelector('#mode-add-rect-2p');

        self.switchAlignX = ctx.element.querySelector('#align-x');
        self.switchAlignY = ctx.element.querySelector('#align-y');
        self.switchAlignScreen = ctx.element.querySelector('#align-screen');
        self.switchAlignGrid = ctx.element.querySelector('#align-grid');

        if (typeof self.alignState !== 'undefined')
        {
            self.switchAlignX.checked = self.alignState.switchAlignX;
            self.switchAlignY.checked = self.alignState.switchAlignY;
            self.switchAlignScreen.checked = self.alignState.switchAlignScreen;
            self.switchAlignGrid.checked = self.alignState.switchAlignGrid;
        }

        self.properties = ctx.element.querySelector('#props');

        self.prefabAddButton = ctx.element.querySelector('#prefab-add');
        self.prefabAddName = ctx.element.querySelector('#prefab-add-name');

        self.dctx = self.canvas.getContext('2d');

        ctx.element.querySelector('#exit').addEventListener('click', () => {
            self.done = true;
        });

        ctx.element.querySelector('#prefab-default').addEventListener('input', () => {
            self.selectedPrefab = self.defaultPrefab;
        });

        ctx.element.querySelector('#prefab-clone').addEventListener('input', () => {
            self.selectedPrefab = 'clone';
        });

        for (const btn of ctx.element.querySelectorAll('.level-save-ls'))
        {
            btn.addEventListener('click', () => {
                const cell = btn.dataset.cell;
                localStorage.setItem(
                    `tm-ugly-rect-editor-1-saves-1-${cell}-ghsrtyaskfdffgbsthsderntsefkgbog`,
                    JSON.stringify(self.objects)
                );
            });
        }

        for (const btn of ctx.element.querySelectorAll('.level-load-ls'))
        {
            btn.addEventListener('click', () => {
                const cell = btn.dataset.cell;
                const v = JSON.parse(localStorage.getItem(
                    `tm-ugly-rect-editor-1-saves-1-${cell}-ghsrtyaskfdffgbsthsderntsefkgbog`,
                ));

                if (v === null)
                {
                    return;
                }

                self.objects = v;
                self.selection = null;
            });
        }

        function createPrefabElement(name, prefab)
        {
            self.prefabs[name] = prefab;

            {
                const div = document.createElement('div');
                div.innerHTML = `
                    <input type="radio" name="prefab"></input><label>Hi</label><button>X</button>
                `;
                const label = div.querySelector('label');
                label.innerText = name;
                const input = div.querySelector('input');
                input.addEventListener('input', () => {
                    self.selectedPrefab = self.prefabs[name];
                });
                const remove = div.querySelector('button');
                remove.addEventListener('click', () => {
                    /* selection default prefab */
                    self.selectedPrefab = self.defaultPrefab;
                    ctx.element.querySelector('#prefab-default').checked = true;

                    document.querySelector('#prefabs').removeChild(div);
                    /* C++ reference? */
                    delete self.prefabs[name];
                });
                document.querySelector('#prefabs').appendChild(div);
            }
        }

        /* loading prefabs */
        for (const prop in self.prefabs) {
            if (Object.prototype.hasOwnProperty.call(self.prefabs, prop)) {
                createPrefabElement(prop, self.prefabs[prop]);
            }
        }

        ctx.element.querySelector('#prefab-ls-save').addEventListener('click', () => {
            /* sertgkserlptykserlkdsertkophkdrtphkdrtpohrtkhdprkkhdrklpthkdrt */
            localStorage.setItem(
                'tm-ugly-rect-editor-1-prefabs-1-ghsrtyaskfdffgbsthsderntsefkgbog',
                JSON.stringify(self.prefabs)
            )
        });

        ctx.element.querySelector('#prefab-ls-load').addEventListener('click', () => {
            const prefabs = JSON.parse(localStorage.getItem('tm-ugly-rect-editor-1-prefabs-1-ghsrtyaskfdffgbsthsderntsefkgbog'));
            const element = document.querySelector('#prefabs');
            self.prefabs = {};

            /* removing all radios except first two */
            while (element.children.length !== 2)
            {
                element.removeChild(element.children[2]);
            }

            for (const prop in prefabs) {
                if (Object.prototype.hasOwnProperty.call(prefabs, prop)) {
                    createPrefabElement(prop, prefabs[prop]);
                }
            }

            self.selectedPrefab = self.defaultPrefab;
            ctx.element.querySelector('#prefab-default').checked = true;
        });

        self.prefabAddButton.addEventListener('click', () => {
            const prefab = {
                color: self.selection.color,
                tag: self.selection.tag,
                data: self.selection.data,
                width: self.selection.width,
                height: self.selection.height
            };

            createPrefabElement(self.prefabAddName.value, prefab);
            self.prefabAddName.value = "";
        });

        ctx.element.querySelector('#export').addEventListener('click', () => {
            ctx.element.querySelector('#export-diag').style.display = 'flex';
            ctx.element.querySelector('#export-diag-text').value = JSON.stringify(self.objects);
        });
/* MARK1 */
        ctx.element.querySelector('#export-dlf').addEventListener('click', () => {
            ctx.element.querySelector('#export-diag').style.display = 'flex';
            ctx.element.querySelector('#export-diag-text').value = export_dlf();
        });

        ctx.element.querySelector('#export-diag-close').addEventListener('click', () => {
            ctx.element.querySelector('#export-diag').style.display = 'none';
        });

        ctx.element.querySelector('#import').addEventListener('click', () => {
            ctx.element.querySelector('#import-diag').style.display = 'flex';
        });

        ctx.element.querySelector('#import-diag-cancel').addEventListener('click', () => {
            ctx.element.querySelector('#import-diag').style.display = 'none';
        });

        ctx.element.querySelector('#import-diag-confirm').addEventListener('click', () => {
            try
            {
                const objects = JSON.parse(ctx.element.querySelector('#import-diag-text').value);
                self.objects = objects;
                self.selection = null;
                self.prefabAddButton.disabled = true;
                ctx.element.querySelector('#import-diag').style.display = 'none';
            }
            catch (error)
            {
                alert(`how dare you...
${error}`);
            }
        });

        self.canvas.addEventListener('mousemove', (e) => {
            const rect = self.canvas.getBoundingClientRect();
            self.mouseX = e.clientX - rect.x;
            self.mouseY = e.clientY - rect.y;

            const align = alignCursor({x: self.mouseX, y: self.mouseY}, ctx);

            self.alignedX = align.x;
            self.alignedY = align.y;

            if (self.moveSelMouseDrag)
            {
                const dx = self.alignedX - self.previousMouseX;
                const dy = self.alignedY - self.previousMouseY;
                self.selection.x += dx;
                self.selection.y += dy;
                showProperties(self.selection);
            }

            if (self.moveScrMouseDrag)
            {
                const dx = self.alignedX - self.previousMouseX;
                const dy = self.alignedY - self.previousMouseY;

                self.offsetX += dx;
                self.offsetY += dy;
            }

            self.previousMouseX = self.alignedX;
            self.previousMouseY = self.alignedY;
        });

        self.canvas.addEventListener('mouseup', (e) => {
            self.moveSelMouseDrag = false;
            self.moveScrMouseDrag = false;
        });

        self.canvas.addEventListener('mousedown', (e) => {
            const rect = self.canvas.getBoundingClientRect();
            const mouseX = e.clientX - rect.x;
            const mouseY = e.clientY - rect.y;

            const align = alignCursor({x: mouseX, y: mouseY}, ctx);

            const alignedX = align.x;
            const alignedY = align.y;

            if (self.modeAddRectRadio.checked)
            {
                const newObj = {
                    x: alignedX - self.offsetX,
                    y: alignedY - self.offsetY,
                    width: self.selectedPrefab.width,
                    height: self.selectedPrefab.height,
                    color: self.selectedPrefab.color,
                    tag: self.selectedPrefab.tag,
                    data: self.selectedPrefab.data,
                };

                if (self.selectedPrefab === 'clone')
                {
                    if (self.selection !== null)
                    {
                        newObj.width = self.selection.width;
                        newObj.height = self.selection.height;
                        newObj.color = self.selection.color;
                        newObj.tag = self.selection.tag;
                        newObj.data = self.selection.data;
                    }
                    else
                    {
                        newObj.width = self.defaultPrefab.width;
                        newObj.height = self.defaultPrefab.height;
                        newObj.color = self.defaultPrefab.color;
                        newObj.tag = self.defaultPrefab.tag;
                        newObj.data = self.defaultPrefab.data;
                    }
                }

                self.objects.push(newObj);

                return;
            }

            if (self.modeAddRect2PRadio.checked)
            {
                if (typeof self.firstPoint === 'undefined')
                {
                    self.firstPoint = {x: self.alignedX, y: self.alignedY};
                }
                else
                {
                    const width = self.alignedX - self.firstPoint.x;
                    const height = self.alignedY - self.firstPoint.y;

                    const newObj = {
                        x: self.firstPoint.x + width / 2 - self.offsetX,
                        y: self.firstPoint.y + height / 2 - self.offsetY,
                        width: Math.abs(width),
                        height: Math.abs(height),
                        color: self.selectedPrefab.color,
                        tag: self.selectedPrefab.tag,
                        data: self.selectedPrefab.data,
                    };

                    if (self.selectedPrefab === 'clone')
                    {
                        if (self.selection !== null)
                        {
                            newObj.color = self.selection.color;
                            newObj.tag = self.selection.tag;
                            newObj.data = self.selection.data;
                        }
                        else
                        {
                            newObj.color = self.defaultPrefab.color;
                            newObj.tag = self.defaultPrefab.tag;
                            newObj.data = self.defaultPrefab.data;
                        }
                    }

                    self.objects.push(newObj);

                    self.firstPoint = undefined;
                }
                return;
            }

            if (self.modeSelectRadio.checked)
            {
                for (let i = self.objects.length - 1; i >= 0; --i)
                {
                    const obj = self.objects[i];

                    if (typeof obj[symbols.hidden] !== 'undefined' && obj[symbols.hidden])
                        continue;

                    if (vmath.rects.inside(
                            { x: mouseX - self.offsetX,
                              y: mouseY - self.offsetY },
                            vmath.rects.max({ x: obj.x,
                              y: obj.y,
                              width: obj.width,
                              height: obj.height },
                              {
                                width: 40,
                                height: 40
                            })))
                        {
                            if (obj === self.selection)
                            {
                                self.moveSelMouseDrag = true;
                            }

                            self.selection = obj;
                            self.prefabAddButton.disabled = false;
                            showProperties(self.selection);

                            return;
                        }
                }
                self.moveScrMouseDrag = true;
                self.selection = null;
                self.prefabAddButton.disabled = true;
                showProperties(self.selection);
                return;
            }
        })
    }

    self.detach = () => {
        if (self.playtest !== null)
        {
            self.playtest.detach();
            return;
        }

        self.alignState = {
            switchAlignX: self.switchAlignX.checked,
            switchAlignY: self.switchAlignY.checked,
            switchAlignScreen: self.switchAlignScreen.checked,
            switchAlignGrid: self.switchAlignGrid.checked,
        };

        ctx.element.innerHTML = ``;

        document.querySelector('body').removeEventListener('keydown', self.keydown);

        /* returning previous elements back */
        for (const child of self.previousChildren)
        {
           ctx.element.appendChild(child);
        }
    }

    self.update = (deltaTime) => {
        /* making canvas use actual size */
        self.canvas.width = 0;
        self.canvas.height = 0;
        const rect = self.canvasContainer.getBoundingClientRect();
        self.canvas.width = rect.width;
        self.canvas.height = rect.height;

        /* of course cornflowerblue */
        self.dctx.fillStyle = "cornflowerblue";
        self.dctx.fillRect(0, 0, self.canvas.width, self.canvas.height);

        /* 640x400 box */
        self.dctx.beginPath();
        self.dctx.strokeStyle = "rgb(0, 0, 0, 20%)";
        self.dctx.strokeRect(0.5 + self.offsetX, 0.5 + self.offsetY, 640, 400)

        /* vertical line */
        self.dctx.strokeStyle = "rgb(0, 0, 0, 50%)";
        self.dctx.beginPath();
        self.dctx.moveTo(0.5 + self.offsetX, 0.5);
        self.dctx.lineTo(0.5 + self.offsetX, self.canvas.height);
        self.dctx.stroke();

        /* horizontal line */
        self.dctx.strokeStyle = "rgb(0, 0, 0, 50%)";
        self.dctx.beginPath();
        self.dctx.moveTo(0.5, 0.5 + self.offsetY);
        self.dctx.lineTo(self.canvas.width, self.offsetY);
        self.dctx.stroke();

        /* grid */
        {
            const d = ctx.element.querySelector('#grid-density').valueAsNumber;
            for (let i = 0; i < self.canvas.width; i += d)
            {
                self.dctx.strokeStyle = "rgb(0, 0, 0, 15%)";
                self.dctx.beginPath();
                self.dctx.moveTo(i + 0.5 + self.offsetX % d, 0.5);
                self.dctx.lineTo(i + 0.5 + self.offsetX % d, self.canvas.height);
                self.dctx.stroke();
            }
            for (let i = 0; i < self.canvas.height; i += d)
            {
                self.dctx.strokeStyle = "rgb(0, 0, 0, 15%)";
                self.dctx.beginPath();
                self.dctx.moveTo(0.5, i + 0.5 + self.offsetY % d);
                self.dctx.lineTo(self.canvas.width, i + 0.5 + self.offsetY % d);
                self.dctx.stroke();
            }
        }

        for (const obj of self.objects)
        {
            if (typeof obj[symbols.hidden] !== 'undefined' && obj[symbols.hidden])
                continue;

            self.dctx.fillStyle = obj.color;
            self.dctx.fillRect(obj.x - obj.width / 2 + self.offsetX,
                               obj.y - obj.height / 2 + self.offsetY,
                               obj.width,
                               obj.height);

            if (obj === self.selection)
            {
                self.dctx.beginPath();
                self.dctx.lineWidth = 4;
                self.dctx.strokeStyle = "rgb(255, 255, 0, 80%)";
                self.dctx.strokeRect(obj.x - obj.width / 2 + self.offsetX,
                               obj.y - obj.height / 2 + self.offsetY,
                               obj.width,
                               obj.height)
            }
        }

        if (self.modeAddRectRadio.checked)
        {
            self.dctx.fillStyle = "rgb(255, 255, 255, 50%)";
            if (self.selectedPrefab === 'clone')
            {
                if (self.selection !== null)
                {
                    self.dctx.fillRect(self.alignedX - self.selection.width / 2,
                                    self.alignedY - self.selection.height / 2,
                                    self.selection.width, self.selection.height);
                }
                else
                {
                    self.dctx.fillRect(self.alignedX - self.defaultPrefab.width / 2,
                                    self.alignedY - self.defaultPrefab.height / 2,
                                    self.defaultPrefab.width, self.defaultPrefab.height);
                }
            }
            else
            {
                self.dctx.fillRect(self.alignedX - self.selectedPrefab.width / 2,
                                self.alignedY - self.selectedPrefab.height / 2,
                                self.selectedPrefab.width, self.selectedPrefab.height);
            }
        }

        if (self.modeAddRect2PRadio.checked)
        {
            if (typeof self.firstPoint !== 'undefined')
            {
                self.dctx.fillStyle = "rgb(255, 255, 255, 50%)";
                self.dctx.fillRect(self.firstPoint.x,
                                self.firstPoint.y,
                                self.alignedX - self.firstPoint.x,
                                self.alignedY - self.firstPoint.y);
            }
        }


        /* drawing cursor */
        self.dctx.fillStyle = "rgb(255, 255, 0, 50%)";
        self.dctx.fillRect(self.alignedX - 8, self.alignedY - 1, 16, 2);
        self.dctx.fillRect(self.alignedX - 1, self.alignedY - 8, 2, 16);
    }

    return self;
}
