local active_border_color = { colors = { "rgba(dcd7baff)", "rgba(7e9cd8ff)" }, angle = 45 }
local inactive_border_color = "rgba(54546dcc)"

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

-- A faint warm glow around the focused window, like a platform lamp in the mist
hl.config({
  decoration = {
    shadow = {
      enabled = true,
      range = 20,
      render_power = 2,
      offset = { 0, 0 },
      color = "rgba(dcd7ba33)",
      color_inactive = "rgba(00000000)",
    },
  },
})
