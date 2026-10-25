let database;

const images = {
};

images.bg0 = new Image();
images.bg0.src = "bg0.png";

images.player = new Image();
images.player.src = "player.png";

images.gold = new Image();
images.gold.src = "gold.png";

const sprites = {
    bg0: {
        image: 'bg0',
        x: 0, y: 0,
        width: 640, height: 400,
    },
};

function addSpritesFromSpritesheet(image, spriteSheet)
{
    for (const spriteName in spriteSheet)
    {
        if (Object.prototype.hasOwnProperty.call(spriteSheet, spriteName))
        {
            const sprite = spriteSheet[spriteName];

            sprites[spriteName] = {
                image: image,
                x: sprite.x, y: sprite.y,
                width: sprite.width, height: sprite.height,
            };
        }
    }
}

addSpritesFromSpritesheet('player', spritesheets.player);
addSpritesFromSpritesheet('gold', spritesheets.gold);

function getHighscore(level)
{
    if (typeof localStorage.getItem('tm-pistoletos-1-highscores-1-ethjkdsrtghkdrkylthjkdprtyjdklrt') === 'undefined')
    {
        localStorage.setItem('tm-pistoletos-1-highscores-1-ethjkdsrtghkdrkylthjkdprtyjdklrt', '{}');
    }
    const obj = JSON.parse(localStorage.getItem('tm-pistoletos-1-highscores-1-ethjkdsrtghkdrkylthjkdprtyjdklrt'));
    if (typeof obj[level] === 'undefined')
    {
        return null;
    }
    return obj[level];
}

function setHighscore(level, score)
{
    if (typeof localStorage.getItem('tm-pistoletos-1-highscores-1-ethjkdsrtghkdrkylthjkdprtyjdklrt') === 'undefined')
    {
        localStorage.setItem('tm-pistoletos-1-highscores-1-ethjkdsrtghkdrkylthjkdprtyjdklrt', '{}');
    }
    const obj = JSON.parse(localStorage.getItem('tm-pistoletos-1-highscores-1-ethjkdsrtghkdrkylthjkdprtyjdklrt'));
    obj[level] = score;
    localStorage.setItem('tm-pistoletos-1-highscores-1-ethjkdsrtghkdrkylthjkdprtyjdklrt', JSON.stringify(obj));
}

function drawSprite(ctx, spriteName, x, y)
{
    const sprite = sprites[spriteName];
    const drawX = x - sprite.width / 2;
    const drawY = y - sprite.height / 2;
    ctx.drawImage(images[sprite.image],
                  sprite.x, sprite.y,
                  sprite.width, sprite.height,
                  drawX, drawY,
                  sprite.width, sprite.height);
}

const animations = {
    playerIdleRh: ['playerIdleRh'],
    playerMovingRh: ['playerMoveRh', 'playerIdleRh'],
    playerJumpRh: ['playerJumpRh'],
    playerIdleLh: ['playerIdleLh'],
    playerMovingLh: ['playerMoveLh', 'playerIdleLh'],
    playerJumpLh: ['playerJumpLh'],
};

function AnimationDrawCtx()
{
    const self = {};

    self.time = 0;

    self.update = (deltaTime) => {
        self.time += deltaTime;
    };

    self.draw = (ctx, animation, x, y) => {
        drawSprite(ctx, animation[Math.floor(self.time * 10 % animation.length)], x, y);
    }

    return self;
}

document.addEventListener('DOMContentLoaded', () => {
    {
        const parser = new DOMParser();
        const databaseScript = document.querySelector('#db');

        database = parser.parseFromString(databaseScript.text, databaseScript.type);

        const screensEls = database.querySelectorAll('screens > *')

        // mapping screens from database
        if (typeof screens === 'undefined')
            screens = { __proto__: null };

        for (const screen of screensEls)
        {
            screens[screen.localName] = (data) => screens.utility.FromDOMNode(screen, data);
        }
    }

    screenRuntime.start(screens.Editor({}));
});
