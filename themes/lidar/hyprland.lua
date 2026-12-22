local active_border_color = { colors = { "rgba(449dabff)", "rgba(e0af68ff)" }, angle = 45 }
local inactive_border_color = "rgba(24283bcc)"

hl.config({
  general = {
    col = {
      active_border = active_border_color,
      inactive_border = inactive_border_color,
    },
  },

  group = {
    col = {
      border_active = active_border_color,
      border_inactive = inactive_border_color,
    },
  },
})

-- A little blue light around the focused window, like the dots on the ground
hl.config({
  decoration = {
    shadow = {
      enabled = true,
      range = 20,
      render_power = 2,
      offset = { 0, 0 },
      color = "rgba(7aa2f733)",
      color_inactive = "rgba(00000000)",
    },
  },
})
