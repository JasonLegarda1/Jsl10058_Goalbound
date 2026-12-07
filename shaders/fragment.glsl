#version 330

uniform sampler2D texture0;
uniform vec2 lightPosition;    // the ball, in world coordinates
uniform float spotlightRadius; // fully lit area around the ball

in vec2 fragTexCoord;
in vec2 fragPosition;
in vec4 fragColor; // tint from DrawTexturePro

out vec4 finalColor;

// Stadium spotlight: everything inside spotlightRadius of the ball is fully
// lit. Outside it, light falls off with distance like a night match under a
// single floodlight. Each level sets its own radius.
const float LINEAR_TERM      = 0.004;  // linear term
const float QUADRATIC_TERM   = 0.00002; // quadratic term
const float MIN_BRIGHTNESS   = 0.28;   // avoid total darkness

float attenuate(float distance, float linearTerm, float quadraticTerm)
{
    float attenuation = 1.0 / (1.0 +
                               linearTerm * distance +
                               quadraticTerm * distance * distance);

    return max(attenuation, MIN_BRIGHTNESS);
}

void main()
{
    float distance = distance(lightPosition, fragPosition);
    float brightness;

    if (distance < spotlightRadius)
    {
        brightness = 1.0;
    }
    else
    {
        brightness = attenuate(distance - spotlightRadius, LINEAR_TERM, QUADRATIC_TERM);
    }

    vec4 color = texture(texture0, fragTexCoord) * fragColor;
    finalColor = vec4(color.rgb * brightness, color.a);
}
