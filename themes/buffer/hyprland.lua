local active_border_color = { colors = { "rgba(81a1c1ff)", "rgba(88c0d0ff)" }, angle = 45 }
local inactive_border_color = "rgba(3b4252cc)"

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

-- A soft blue glow around the focused window
hl.config({
  decoration = {
    shadow = {
      enabled = true,
      range = 20,
      render_power = 2,
      offset = { 0, 0 },
      color = "rgba(81a1c133)",
      color_inactive = "rgba(00000000)",
    },
  },
})
