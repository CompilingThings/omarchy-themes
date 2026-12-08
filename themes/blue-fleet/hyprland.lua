local active_border_color = { colors = { "rgba(e860b0ff)", "rgba(4e9af0ff)" }, angle = 45 }
local inactive_border_color = "rgba(161c2acc)"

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

-- A faint pink glow around the focused window
hl.config({
  decoration = {
    shadow = {
      enabled = true,
      range = 20,
      render_power = 2,
      offset = { 0, 0 },
      color = "rgba(e860b033)",
      color_inactive = "rgba(00000000)",
    },
  },
})
